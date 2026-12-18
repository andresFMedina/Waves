// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Effects/WAV_ExperienceEffect.h"

#include "AbilitySystem/AttributeSet/WAV_PlayerAttributeSet.h"
#include "Utils/GameplayTags.h"

UWAV_ExperienceEffect::UWAV_ExperienceEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	FSetByCallerFloat SetByCaller;
	SetByCaller.DataTag = WavesTags::Data::Experience;

	FGameplayModifierInfo ExperienceModifier;
	ExperienceModifier.Attribute = UWAV_PlayerAttributeSet::GetCurrentExperienceAttribute();
	ExperienceModifier.ModifierOp = EGameplayModOp::AddBase;
	ExperienceModifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(SetByCaller);

	Modifiers.Add(ExperienceModifier);
}
