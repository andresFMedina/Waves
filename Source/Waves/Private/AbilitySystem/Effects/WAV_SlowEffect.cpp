// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Effects/WAV_SlowEffect.h"

#include "AbilitySystem/AttributeSet/WAV_BaseAttributeSet.h"

UWAV_SlowEffect::UWAV_SlowEffect()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(DefaultSlowDuration));

	FGameplayModifierInfo SlowModifier;
	SlowModifier.Attribute = UWAV_BaseAttributeSet::GetMoveSpeedMultiplierAttribute();
	SlowModifier.ModifierOp = EGameplayModOp::MultiplyAdditive;
	SlowModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(DefaultSlowMultiplier));
	Modifiers.Add(SlowModifier);

	PRAGMA_DISABLE_DEPRECATION_WARNINGS
	StackingType = EGameplayEffectStackingType::AggregateByTarget;
	PRAGMA_ENABLE_DEPRECATION_WARNINGS
	StackLimitCount = 1;
	StackDurationRefreshPolicy = EGameplayEffectStackingDurationPolicy::RefreshOnSuccessfulApplication;
	StackPeriodResetPolicy = EGameplayEffectStackingPeriodPolicy::ResetOnSuccessfulApplication;
	StackExpirationPolicy = EGameplayEffectStackingExpirationPolicy::ClearEntireStack;
}
