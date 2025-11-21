// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WAV_BaseAttributeSet.h"
#include "WAV_PlayerAttributeSet.generated.h"

/**
 * 
 */
UCLASS()
class WAVES_API UWAV_PlayerAttributeSet : public UWAV_BaseAttributeSet
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category="Waves|Attributes")
	FGameplayAttributeData CurrentExperience;
	ATTRIBUTE_ACCESSORS(ThisClass, CurrentExperience)

	UPROPERTY(BlueprintReadOnly, Category="Waves|Attributes")
	FGameplayAttributeData ExperienceForNextLevel;
	ATTRIBUTE_ACCESSORS(ThisClass, ExperienceForNextLevel)

	UPROPERTY(BlueprintReadOnly, Category="Waves|Attributes")
	FGameplayAttributeData Money;
	ATTRIBUTE_ACCESSORS(ThisClass, Money)

	
	
};
