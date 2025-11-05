// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WAV_PlayerState.h"

#include "AbilitySystemComponent.h"

AWAV_PlayerState::AWAV_PlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>("AbilitySystemComponent");
	AttributeSet = CreateDefaultSubobject<UAttributeSet>("AttributeSet");
}

UAbilitySystemComponent* AWAV_PlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}
