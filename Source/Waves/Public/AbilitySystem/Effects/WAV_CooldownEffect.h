// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "WAV_CooldownEffect.generated.h"

/**
 * Generic cooldown: HasDuration with the SetByCaller duration WavesTags.Data.Cooldown.
 * UWAV_GameplayAbility applies it with the ability's CooldownTags as dynamic granted tags
 * and the duration already reduced by the owner's CooldownReduction.
 */
UCLASS()
class WAVES_API UWAV_CooldownEffect : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UWAV_CooldownEffect();
};
