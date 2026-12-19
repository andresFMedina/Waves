// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "WAV_SlowEffect.generated.h"

/**
 * Slow: multiplies MoveSpeedMultiplier by SlowMultiplier for SlowDuration seconds.
 * One stack per target; reapplying refreshes the duration instead of slowing further.
 * UWAV_BlueprintLibrary::ApplySlow also grants WavesTags.Status.Slowed while it lasts.
 * GE_Slow (Content/Waves/AbilitySystem/Effects) is the Blueprint child used by the content.
 */
UCLASS()
class WAVES_API UWAV_SlowEffect : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UWAV_SlowEffect();

	static constexpr float DefaultSlowMultiplier = 0.5f;
	static constexpr float DefaultSlowDuration = 3.f;
};
