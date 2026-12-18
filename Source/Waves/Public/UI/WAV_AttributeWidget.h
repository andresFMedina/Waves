// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/AttributeSet/WAV_PlayerAttributeSet.h"
#include "Blueprint/UserWidget.h"
#include "WAV_AttributeWidget.generated.h"

class UAttributeSet;
class UAbilitySystemComponent;
/**
 * 
 */
UCLASS()
class WAVES_API UWAV_AttributeWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	FGameplayAttribute Attribute;
	FGameplayAttribute MaxAttribute;

	void OnAttributeChanged(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair, UWAV_PlayerAttributeSet* AttributeSet);
	void OnSingleAttributeChanged(const FGameplayAttribute& AttributeChanged, UWAV_PlayerAttributeSet* AttributeSet);

	bool MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair);

	UFUNCTION(BlueprintImplementableEvent, meta=(DisplayName="OnAttributeChanged"))
	void BP_OnAttributeChanged(float NewValue, float NewMaxValue);
protected:	
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS);
};
