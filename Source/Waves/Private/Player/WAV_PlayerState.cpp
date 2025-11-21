// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WAV_PlayerState.h"
#include "AbilitySystem/WAV_AbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/WAV_PlayerAttributeSet.h"

AWAV_PlayerState::AWAV_PlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UWAV_AbilitySystemComponent>("AbilitySystemComponent");
	AttributeSet = CreateDefaultSubobject<UWAV_PlayerAttributeSet>("AttributeSet");
}

UAbilitySystemComponent* AWAV_PlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}


