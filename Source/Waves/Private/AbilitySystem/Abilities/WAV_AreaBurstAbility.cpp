// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/WAV_AreaBurstAbility.h"

#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AbilitySystem/Effects/WAV_SlowEffect.h"
#include "Character/BaseCharacter.h"
#include "Components/CapsuleComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "NiagaraFunctionLibrary.h"
#include "Utils/GameplayTags.h"
#include "Utils/WAV_BlueprintLibrary.h"

UWAV_AreaBurstAbility::UWAV_AreaBurstAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	BurstEventTag = WavesTags::Events::AreaBurst;
	SlowEffect = UWAV_SlowEffect::StaticClass();
}

void UWAV_AreaBurstAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	// Listen before the Blueprint graph plays the montage that sends the event.
	if (BurstEventTag.IsValid())
	{
		UAbilityTask_WaitGameplayEvent* WaitBurstTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, BurstEventTag, nullptr, true, true);
		WaitBurstTask->EventReceived.AddDynamic(this, &ThisClass::OnBurstEvent);
		WaitBurstTask->ReadyForActivation();
	}

	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

TArray<AActor*> UWAV_AreaBurstAbility::PerformBurst()
{
	TArray<AActor*> HitActors;

	AActor* Avatar = GetAvatarActorFromActorInfo();
	UWorld* World = Avatar ? Avatar->GetWorld() : nullptr;
	if (!World) return HitActors;

	const FVector Center = Avatar->GetActorLocation();

	FCollisionQueryParams Params(SCENE_QUERY_STAT(WAV_AreaBurst), false, Avatar);
	TArray<FOverlapResult> Overlaps;
	World->OverlapMultiByObjectType(Overlaps, Center, FQuat::Identity, FCollisionObjectQueryParams(ECC_Pawn), FCollisionShape::MakeSphere(Radius), Params);

	TSet<AActor*> Processed;
	for (const FOverlapResult& Overlap : Overlaps)
	{
		AActor* Target = Overlap.GetActor();
		if (!Target || Processed.Contains(Target)) continue;
		Processed.Add(Target);

		if (!UWAV_BlueprintLibrary::ApplyDamage(Avatar, Target, BaseDamage)) continue;
		HitActors.Add(Target);

		const ABaseCharacter* TargetCharacter = Cast<ABaseCharacter>(Target);
		if (!TargetCharacter || TargetCharacter->IsAlive())
		{
			UWAV_BlueprintLibrary::ApplySlow(Avatar, Target, SlowEffect);
		}
	}

#if ENABLE_DRAW_DEBUG
	if (bDrawDebug)
	{
		DrawDebugSphere(World, Center, Radius, 24, HitActors.Num() > 0 ? FColor::Cyan : FColor::Blue, false, 2.f);
	}
#endif

	if (BurstFX)
	{
		const ACharacter* AvatarCharacter = Cast<ACharacter>(Avatar);
		const float HalfHeight = AvatarCharacter && AvatarCharacter->GetCapsuleComponent() ? AvatarCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() : 0.f;
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(Avatar, BurstFX, Center - FVector(0.f, 0.f, HalfHeight), FRotator::ZeroRotator, FVector(BurstFXScale));
	}

	OnBurst(Center, HitActors);
	return HitActors;
}

void UWAV_AreaBurstAbility::OnBurstEvent(FGameplayEventData Payload)
{
	PerformBurst();
}
