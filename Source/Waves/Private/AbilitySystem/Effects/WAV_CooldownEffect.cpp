// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Effects/WAV_CooldownEffect.h"

#include "Utils/GameplayTags.h"

UWAV_CooldownEffect::UWAV_CooldownEffect()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;

	FSetByCallerFloat SetByCaller;
	SetByCaller.DataTag = WavesTags::Data::Cooldown;
	DurationMagnitude = FGameplayEffectModifierMagnitude(SetByCaller);
}
