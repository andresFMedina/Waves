// Fill out your copyright notice in the Description page of Project Settings.


#include "Utils/WAV_BlueprintLibrary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/WAV_BaseAttributeSet.h"
#include "AbilitySystem/AttributeSet/WAV_PlayerAttributeSet.h"
#include "AbilitySystem/Effects/WAV_DamageEffect.h"
#include "AbilitySystem/Effects/WAV_ExperienceEffect.h"
#include "Character/BaseCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Utils/GameplayTags.h"

bool UWAV_BlueprintLibrary::AreHostile(const AActor* A, const AActor* B)
{
	if (!A || !B || A == B) return false;

	const bool bAIsPlayer = A->ActorHasTag(WAVTags::Player);
	const bool bAIsEnemy = A->ActorHasTag(WAVTags::Enemy);
	const bool bBIsPlayer = B->ActorHasTag(WAVTags::Player);
	const bool bBIsEnemy = B->ActorHasTag(WAVTags::Enemy);

	return (bAIsPlayer && bBIsEnemy) || (bAIsEnemy && bBIsPlayer);
}

float UWAV_BlueprintLibrary::GetAttackPower(const AActor* Actor)
{
	const UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(const_cast<AActor*>(Actor));
	if (!ASC) return 1.f;

	const FGameplayAttribute AttackPowerAttribute = UWAV_BaseAttributeSet::GetAttackPowerAttribute();
	return ASC->HasAttributeSetForAttribute(AttackPowerAttribute) ? ASC->GetNumericAttribute(AttackPowerAttribute) : 1.f;
}

bool UWAV_BlueprintLibrary::ApplyDamage(AActor* Source, AActor* Target, float BaseDamage)
{
	if (BaseDamage <= 0.f || !AreHostile(Source, Target)) return false;

	const ABaseCharacter* TargetCharacter = Cast<ABaseCharacter>(Target);
	if (TargetCharacter && !TargetCharacter->IsAlive()) return false;

	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Target);
	if (!TargetASC) return false;

	// A source without ability system (e.g. a trap) still deals damage, applied by the target to itself.
	UAbilitySystemComponent* SourceASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Source);
	UAbilitySystemComponent* ApplyingASC = SourceASC ? SourceASC : TargetASC;

	FGameplayEffectContextHandle Context = ApplyingASC->MakeEffectContext();
	Context.AddInstigator(Source, Source);

	const FGameplayEffectSpecHandle Spec = ApplyingASC->MakeOutgoingSpec(UWAV_DamageEffect::StaticClass(), 1.f, Context);
	if (!Spec.IsValid()) return false;

	const float Damage = BaseDamage * GetAttackPower(Source);
	Spec.Data->SetSetByCallerMagnitude(WavesTags::Data::Damage, Damage);
	ApplyingASC->ApplyGameplayEffectSpecToTarget(*Spec.Data.Get(), TargetASC);

	if (!TargetCharacter || TargetCharacter->IsAlive())
	{
		FGameplayEventData Payload;
		Payload.EventTag = WavesTags::Events::Enemy::HitReact;
		Payload.Instigator = Source;
		Payload.Target = Target;
		Payload.EventMagnitude = Damage;
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Target, WavesTags::Events::Enemy::HitReact, Payload);
	}

	return true;
}

bool UWAV_BlueprintLibrary::GrantExperience(AActor* Recipient, float Amount)
{
	if (Amount <= 0.f) return false;

	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Recipient);
	if (!ASC || !ASC->HasAttributeSetForAttribute(UWAV_PlayerAttributeSet::GetCurrentExperienceAttribute())) return false;

	const FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(UWAV_ExperienceEffect::StaticClass(), 1.f, ASC->MakeEffectContext());
	if (!Spec.IsValid()) return false;

	Spec.Data->SetSetByCallerMagnitude(WavesTags::Data::Experience, Amount);
	ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	return true;
}

Waves_EHitDirection UWAV_BlueprintLibrary::GetHitDirection(const FVector& TargetForward, const FVector& ToInstigator)
{
	const float Dot = FVector::DotProduct(TargetForward, ToInstigator);
	if (Dot < -0.5f)
	{
		return Waves_EHitDirection::HD_Back;
	}
	if (Dot < 0.5f)
	{
		//Either Left or Right
		const FVector Cross = FVector::CrossProduct(TargetForward, ToInstigator);
		if (Cross.Z < 0.f)
		{
			return Waves_EHitDirection::HD_Left;
		}
		return Waves_EHitDirection::HD_Right;
	}

	return Waves_EHitDirection::HD_Forward;
}

FName UWAV_BlueprintLibrary::GetHitDirectionName(const Waves_EHitDirection HitDirection)
{
	switch (HitDirection)
	{
	case Waves_EHitDirection::HD_Back: return TEXT("Back");
	case Waves_EHitDirection::HD_Left: return TEXT("Left");
	case Waves_EHitDirection::HD_Right: return TEXT("Right");
	case Waves_EHitDirection::HD_Forward: return TEXT("Forward");
	default: return TEXT("None");
	}
}

FName UWAV_BlueprintLibrary::GetDashDirectionName(const FVector& LastInputDirection)
{	
	if (LastInputDirection.X < 0.f && LastInputDirection.Y < 0.f) return TEXT("BackLeft");
	if (LastInputDirection.X < 0.f && LastInputDirection.Y > 0.f) return TEXT("ForwardLeft");
	if (LastInputDirection.X > 0.f && LastInputDirection.Y < 0.f) return TEXT("BackRight");
	if (LastInputDirection.X > 0.f && LastInputDirection.Y > 0.f) return TEXT("ForwardRight");
	if (LastInputDirection.X > 0.f) return TEXT("Right");
	if (LastInputDirection.X < 0.f) return TEXT("Left");
	if (LastInputDirection.Y < 0.f) return TEXT("Back");
	return TEXT("Forward");
	
}

FClosestActorWithTagResult UWAV_BlueprintLibrary::FindClosestActorWithTag(const UObject* WorldContextObject, const FVector& Origin,
                                                                          const FName& Tag)
{
	TArray<AActor*> ActorsWithTag;
	UGameplayStatics::GetAllActorsWithTag(WorldContextObject, Tag, ActorsWithTag);

	float ClosestDistance = TNumericLimits<float>::Max();
	AActor* ClosestActor = nullptr;

	for (AActor* Actor : ActorsWithTag)
	{
		if (!IsValid(Actor)) continue;
		auto BaseCharacter = Cast<ABaseCharacter>(Actor);
		if (!IsValid(BaseCharacter) || !BaseCharacter->IsAlive()) continue;

		const float Distance = FVector::Dist(Origin, BaseCharacter->GetActorLocation());
		if (Distance < ClosestDistance)
		{
			ClosestDistance = Distance;
			ClosestActor = Actor;
		}
	}

	FClosestActorWithTagResult Result;
	Result.Actor = ClosestActor;
	Result.Distance = ClosestDistance;

	return Result;
}
