// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WAV_BaseAttributeSet.h"
#include "WAV_PlayerAttributeSet.generated.h"

/**
 * Player attributes: experience and level on top of the base combat attributes.
 * Adding CurrentExperience (UWAV_ExperienceEffect) converts every full ExperienceForNextLevel into a Level:
 * the leftover experience is kept and the threshold grows by ExperienceGrowthFactor per level.
 * Listen to the Level attribute (UWAV_ProgressionComponent does) to react to level ups.
 */
UCLASS()
class WAVES_API UWAV_PlayerAttributeSet : public UWAV_BaseAttributeSet
{
	GENERATED_BODY()

public:
	UWAV_PlayerAttributeSet();

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;

	UPROPERTY(BlueprintReadOnly, Category="Waves|Attributes")
	FGameplayAttributeData CurrentExperience;
	ATTRIBUTE_ACCESSORS(ThisClass, CurrentExperience)

	UPROPERTY(BlueprintReadOnly, Category="Waves|Attributes")
	FGameplayAttributeData ExperienceForNextLevel;
	ATTRIBUTE_ACCESSORS(ThisClass, ExperienceForNextLevel)

	/** Player level, starts at 1. */
	UPROPERTY(BlueprintReadOnly, Category="Waves|Attributes")
	FGameplayAttributeData Level;
	ATTRIBUTE_ACCESSORS(ThisClass, Level)

	/** Fraction (0..MaxCooldownReduction) removed from ability cooldowns. Used by the cooldowns of phase 4. */
	UPROPERTY(BlueprintReadOnly, Category="Waves|Attributes")
	FGameplayAttributeData CooldownReduction;
	ATTRIBUTE_ACCESSORS(ThisClass, CooldownReduction)

	UPROPERTY(BlueprintReadOnly, Category="Waves|Attributes")
	FGameplayAttributeData Money;
	ATTRIBUTE_ACCESSORS(ThisClass, Money)

	/** ExperienceForNextLevel is multiplied by this on each level up. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Waves|Progression", meta=(ClampMin="1.0"))
	float ExperienceGrowthFactor = 1.3f;

	/** Threshold used when ExperienceForNextLevel was never initialized (avoids leveling up on every point). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Waves|Progression", meta=(ClampMin="1.0"))
	float DefaultExperienceForNextLevel = 50.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Waves|Progression", meta=(ClampMin="0.0", ClampMax="0.95"))
	float MaxCooldownReduction = 0.6f;

private:
	/** Converts accumulated experience into levels. */
	void ProcessLevelUps();
};
