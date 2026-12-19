// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/WAV_GameplayAbility.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/WAV_PlayerAttributeSet.h"
#include "AbilitySystem/Effects/WAV_CooldownEffect.h"
#include "Utils/GameplayTags.h"

UWAV_GameplayAbility::UWAV_GameplayAbility()
{
	CooldownEffectClass = UWAV_CooldownEffect::StaticClass();
}

void UWAV_GameplayAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	if (bCommitOnActivate && !CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

const FGameplayTagContainer* UWAV_GameplayAbility::GetCooldownTags() const
{
	return CooldownTags.IsEmpty() ? Super::GetCooldownTags() : &CooldownTags;
}

void UWAV_GameplayAbility::ApplyCooldown(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const
{
	if (CooldownDuration <= 0.f || !ActorInfo) return;

	if (!CooldownEffectClass)
	{
		Super::ApplyCooldown(Handle, ActorInfo, ActivationInfo);
		return;
	}

	const FGameplayEffectSpecHandle Spec = MakeOutgoingGameplayEffectSpec(Handle, ActorInfo, ActivationInfo, CooldownEffectClass, GetAbilityLevel(Handle, ActorInfo));
	if (!Spec.IsValid()) return;

	Spec.Data->DynamicGrantedTags.AppendTags(CooldownTags);
	Spec.Data->SetSetByCallerMagnitude(WavesTags::Data::Cooldown, ComputeCooldownDuration(CooldownDuration, ActorInfo->AbilitySystemComponent.Get()));
	ApplyGameplayEffectSpecToOwner(Handle, ActorInfo, ActivationInfo, Spec);
}

float UWAV_GameplayAbility::GetEffectiveCooldownDuration() const
{
	return ComputeCooldownDuration(CooldownDuration, GetAbilitySystemComponentFromActorInfo());
}

float UWAV_GameplayAbility::ComputeCooldownDuration(float BaseDuration, const UAbilitySystemComponent* ASC)
{
	float Reduction = 0.f;
	const FGameplayAttribute ReductionAttribute = UWAV_PlayerAttributeSet::GetCooldownReductionAttribute();
	if (ASC && ASC->HasAttributeSetForAttribute(ReductionAttribute))
	{
		Reduction = FMath::Clamp(ASC->GetNumericAttribute(ReductionAttribute), 0.f, 0.95f);
	}
	return FMath::Max(BaseDuration, 0.f) * (1.f - Reduction);
}
