// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WAV_PlayerState.h"
#include "AbilitySystem/WAV_AbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/WAV_PlayerAttributeSet.h"
#include "Progression/WAV_ProgressionComponent.h"

AWAV_PlayerState::AWAV_PlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UWAV_AbilitySystemComponent>("AbilitySystemComponent");
	AttributeSet = CreateDefaultSubobject<UWAV_PlayerAttributeSet>("AttributeSet");
	ProgressionComponent = CreateDefaultSubobject<UWAV_ProgressionComponent>("ProgressionComponent");
}

UAbilitySystemComponent* AWAV_PlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}


