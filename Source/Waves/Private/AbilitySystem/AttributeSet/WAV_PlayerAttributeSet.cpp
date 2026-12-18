// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AttributeSet/WAV_PlayerAttributeSet.h"

#include "GameplayEffectExtension.h"

UWAV_PlayerAttributeSet::UWAV_PlayerAttributeSet()
{
	InitLevel(1.f);
}

void UWAV_PlayerAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetCooldownReductionAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, MaxCooldownReduction);
	}
	else if (Attribute == GetLevelAttribute())
	{
		NewValue = FMath::Max(NewValue, 1.f);
	}
	else if (Attribute == GetCurrentExperienceAttribute() || Attribute == GetExperienceForNextLevelAttribute())
	{
		NewValue = FMath::Max(NewValue, 0.f);
	}
}

void UWAV_PlayerAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	// Only real gains: the init effect overrides CurrentExperience to 0 and must not level up.
	if (Data.EvaluatedData.Attribute == GetCurrentExperienceAttribute() && Data.EvaluatedData.Magnitude > 0.f)
	{
		ProcessLevelUps();
	}
}

void UWAV_PlayerAttributeSet::ProcessLevelUps()
{
	if (GetExperienceForNextLevel() <= 0.f)
	{
		SetExperienceForNextLevel(DefaultExperienceForNextLevel);
	}

	float Experience = GetCurrentExperience();
	float Threshold = GetExperienceForNextLevel();
	int32 LevelsGained = 0;

	// Several levels can be gained at once (big rewards); listeners of Level see the whole jump and queue them.
	while (Experience >= Threshold && LevelsGained < 100)
	{
		Experience -= Threshold;
		Threshold = FMath::RoundToFloat(Threshold * ExperienceGrowthFactor);
		++LevelsGained;
	}

	if (LevelsGained == 0) return;

	SetCurrentExperience(Experience);
	SetExperienceForNextLevel(Threshold);
	SetLevel(GetLevel() + LevelsGained);
}
