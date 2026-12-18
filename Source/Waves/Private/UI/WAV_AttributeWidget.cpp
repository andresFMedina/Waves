// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WAV_AttributeWidget.h"

#include "Character/BaseCharacter.h"

void UWAV_AttributeWidget::OnAttributeChanged(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair,
	UWAV_PlayerAttributeSet* AttributeSet)
{
	const float AttributeValue = Pair.Key.GetNumericValue(AttributeSet);
	const float MaxAttributeValue = Pair.Value.GetNumericValue(AttributeSet);

	BP_OnAttributeChanged(AttributeValue, MaxAttributeValue);
}

void UWAV_AttributeWidget::OnSingleAttributeChanged(const FGameplayAttribute& AttributeChanged, UWAV_PlayerAttributeSet* AttributeSet)
{
	const float AttributeValue = AttributeChanged.GetNumericValue(AttributeSet);

	BP_OnAttributeChanged(AttributeValue, -1);
}

bool UWAV_AttributeWidget::MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair)
{
	return Pair.Key == Attribute && Pair.Value == MaxAttribute;
}

void UWAV_AttributeWidget::NativeConstruct()
{
	Super::NativeConstruct();

	APlayerController* PC = GetOwningPlayer();
	if (ABaseCharacter* Character = PC ? Cast<ABaseCharacter>(PC->GetPawn()) : nullptr)
	{
		if (Character->GetAbilitySystemComponent())
		{
			//Bind
			return;
		}
		Character->OnASCInitialized.AddDynamic(this, &ThisClass::OnASCInitialized);
		
	}
}

void UWAV_AttributeWidget::NativeDestruct()
{
	Super::NativeDestruct();
}

void UWAV_AttributeWidget::OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	
}
