// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/WAV_DamageAbility.h"

#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Utils/GameplayTags.h"
#include "Utils/WAV_BlueprintLibrary.h"

UWAV_DamageAbility::UWAV_DamageAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	DamageEventTag = WavesTags::Events::MeleeHit;
}

void UWAV_DamageAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	// Start listening before the Blueprint graph runs (it plays the montage that sends the events).
	if (DamageEventTag.IsValid())
	{
		UAbilityTask_WaitGameplayEvent* WaitHitTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, DamageEventTag, nullptr, false, true);
		WaitHitTask->EventReceived.AddDynamic(this, &ThisClass::OnDamageEvent);
		WaitHitTask->ReadyForActivation();
	}

	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

bool UWAV_DamageAbility::ApplyDamageTo(AActor* Target)
{
	return UWAV_BlueprintLibrary::ApplyDamage(GetAvatarActorFromActorInfo(), Target, BaseDamage);
}

void UWAV_DamageAbility::OnDamageEvent(FGameplayEventData Payload)
{
	AActor* Target = const_cast<AActor*>(Payload.Target.Get());
	if (ApplyDamageTo(Target))
	{
		OnDamageApplied(Target, Payload);
	}
}
