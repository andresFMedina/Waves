// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "WAV_ExperienceEffect.generated.h"

/**
 * Instant effect that adds the SetByCaller magnitude WavesTags.Data.Experience to the player's CurrentExperience.
 * Apply it through UWAV_BlueprintLibrary::GrantExperience. UWAV_PlayerAttributeSet turns the experience into levels.
 */
UCLASS()
class WAVES_API UWAV_ExperienceEffect : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UWAV_ExperienceEffect();
};
