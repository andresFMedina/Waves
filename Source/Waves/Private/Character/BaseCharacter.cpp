// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BaseCharacter.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/WAV_BaseAttributeSet.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Components/CapsuleComponent.h"
#include "GameplayEffectExtension.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Utils/GameplayTags.h"

namespace WAVTags
{
	const FName Player = TEXT("Player");
	const FName Enemy = TEXT("Enemy");
}

// Sets default values
ABaseCharacter::ABaseCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
}

UAbilitySystemComponent* ABaseCharacter::GetAbilitySystemComponent() const
{
	return nullptr;
}

void ABaseCharacter::GiveStartupAbilities()
{
	if (!GetAbilitySystemComponent()) return;

	for (const auto& Ability : StartupAbilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Ability);
		GetAbilitySystemComponent()->GiveAbility(AbilitySpec);
	}
}

void ABaseCharacter::ApplyGameplayEffect(TSubclassOf<UGameplayEffect> GE_ToApply, float Level) const
{
	checkf(GE_ToApply, TEXT("Invalid GameplayEffect To Apply"));

	const FGameplayEffectContextHandle EffectContext= GetAbilitySystemComponent()->MakeEffectContext();
	const FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(GE_ToApply, Level, EffectContext);

	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}

void ABaseCharacter::InitializeAttributes() const
{
	ApplyGameplayEffect(InitAttributesEffect, CharacterLevel);
}

void ABaseCharacter::BindAttributeCallbacks()
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC || HealthChangedHandle.IsValid()) return;

	HealthChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UWAV_BaseAttributeSet::GetHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);

	BaseMaxWalkSpeed = GetCharacterMovement()->MaxWalkSpeed;
	const FGameplayAttribute MoveSpeedAttribute = UWAV_BaseAttributeSet::GetMoveSpeedMultiplierAttribute();
	MoveSpeedChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(MoveSpeedAttribute).AddUObject(this, &ThisClass::OnMoveSpeedMultiplierChanged);
	if (ASC->HasAttributeSetForAttribute(MoveSpeedAttribute))
	{
		ApplyMoveSpeedMultiplier(ASC->GetNumericAttribute(MoveSpeedAttribute));
	}
}

void ABaseCharacter::OnMoveSpeedMultiplierChanged(const FOnAttributeChangeData& Data)
{
	ApplyMoveSpeedMultiplier(Data.NewValue);
}

void ABaseCharacter::ApplyMoveSpeedMultiplier(float Multiplier)
{
	if (BaseMaxWalkSpeed <= 0.f) return;
	GetCharacterMovement()->MaxWalkSpeed = BaseMaxWalkSpeed * FMath::Max(Multiplier, 0.f);
}

void ABaseCharacter::OnHealthChanged(const FOnAttributeChangeData& Data)
{
	if (!bIsAlive) return;

	if (Data.NewValue < Data.OldValue && Data.GEModData)
	{
		LastDamageInstigator = Data.GEModData->EffectSpec.GetContext().GetOriginalInstigator();
	}

	if (Data.NewValue <= 0.f && Data.OldValue > 0.f)
	{
		HandleDeath();
	}
	else if (Data.NewValue < Data.OldValue)
	{
		PlayHitReact();
	}
}

void ABaseCharacter::HandleDeath()
{
	if (!bIsAlive) return;
	bIsAlive = false;

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->CancelAllAbilities();
		ASC->AddLooseGameplayTag(WavesTags::Status::Dead);
	}

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->StopMovementImmediately();
	Movement->DisableMovement();

	if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
	{
		AnimInstance->Montage_Stop(0.1f);
	}

	const float DeathDuration = PlayAnimationOnSlot(DeathAnimation, 0.f);
	if (DeathDuration > 0.f)
	{
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		// Freeze on the last frame so the montage does not blend back to idle.
		TWeakObjectPtr<ABaseCharacter> WeakThis(this);
		GetWorldTimerManager().SetTimer(DeathPoseTimerHandle, [WeakThis]()
		{
			if (WeakThis.IsValid())
			{
				WeakThis->GetMesh()->bPauseAnims = true;
			}
		}, FMath::Max(DeathDuration - 0.05f, 0.01f), false);
	}
	else
	{
		GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));
		GetMesh()->SetSimulatePhysics(true);
	}

	OnDeath.Broadcast(this);
}

void ABaseCharacter::PlayHitReact()
{
	if (!HitReactAnimation) return;

	const float Now = GetWorld()->GetTimeSeconds();
	if (Now - LastHitReactTime < HitReactCooldown) return;

	if (!bHitReactInterruptsMontages)
	{
		const UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		if (AnimInstance && AnimInstance->IsAnyMontagePlaying()) return;
	}

	if (PlayAnimationOnSlot(HitReactAnimation) > 0.f)
	{
		LastHitReactTime = Now;
	}
}

float ABaseCharacter::PlayAnimationOnSlot(UAnimSequenceBase* Animation, float BlendOutTime)
{
	if (!Animation) return 0.f;

	UAnimInstance* AnimInstance = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInstance) return 0.f;

	if (UAnimMontage* Montage = Cast<UAnimMontage>(Animation))
	{
		return AnimInstance->Montage_Play(Montage);
	}

	const UAnimMontage* DynamicMontage = AnimInstance->PlaySlotAnimationAsDynamicMontage(Animation, AnimSlotName, 0.1f, BlendOutTime);
	return DynamicMontage ? DynamicMontage->GetPlayLength() : 0.f;
}

void ABaseCharacter::RotateToTarget_Implementation(AActor* RotateTarget)
{
	if (!RotateTarget) return;

	FVector ToTarget = RotateTarget->GetActorLocation() - GetActorLocation();
	ToTarget.Z = 0.f;
	if (ToTarget.IsNearlyZero()) return;

	SetActorRotation(FRotator(0.f, ToTarget.Rotation().Yaw, 0.f));
}
