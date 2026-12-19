// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Effects/WAV_DamageEffect.h"

#include "AbilitySystem/AttributeSet/WAV_BaseAttributeSet.h"
#include "Utils/GameplayTags.h"

UWAV_DamageEffect::UWAV_DamageEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	FSetByCallerFloat SetByCaller;
	SetByCaller.DataTag = WavesTags::Data::Damage;

	FGameplayModifierInfo DamageModifier;
	DamageModifier.Attribute = UWAV_BaseAttributeSet::GetIncomingDamageAttribute();
	DamageModifier.ModifierOp = EGameplayModOp::AddBase;
	DamageModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(SetByCaller);

	Modifiers.Add(DamageModifier);
}
