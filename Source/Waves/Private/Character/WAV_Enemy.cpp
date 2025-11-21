// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WAV_Enemy.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/WAV_AbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/WAV_BaseAttributeSet.h"


// Sets default values
AWAV_Enemy::AWAV_Enemy()
{	
	PrimaryActorTick.bCanEverTick = false;

	AbilitySystemComponent = CreateDefaultSubobject<UWAV_AbilitySystemComponent>("AbilitySystemComponent");
	AttributeSet = CreateDefaultSubobject<UWAV_BaseAttributeSet>("AttributeSet");
}

UAbilitySystemComponent* AWAV_Enemy::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AWAV_Enemy::BeginPlay()
{
	Super::BeginPlay();

	if (!GetAbilitySystemComponent()) return;

	GetAbilitySystemComponent()->InitAbilityActorInfo(this,this);
	OnASCInitialized.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());

	GiveStartupAbilities();
	InitializeAttributes();

	UWAV_BaseAttributeSet* BaseAttributeSet = Cast<UWAV_BaseAttributeSet>(GetAttributeSet());
	if (!BaseAttributeSet) return;
	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(BaseAttributeSet->GetHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
}

void AWAV_Enemy::HandleDeath()
{
	Super::HandleDeath();
}


