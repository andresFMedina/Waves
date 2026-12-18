// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "WAV_DamageEffect.generated.h"

/**
 * Instant effect that adds the SetByCaller magnitude WavesTags.Data.Damage to the IncomingDamage meta attribute.
 * Apply it through UWAV_BlueprintLibrary::ApplyDamage, which scales the damage by the source's AttackPower.
 * A Blueprint child (GE_Damage) can be used to add cues or extra tags.
 */
UCLASS()
class WAVES_API UWAV_DamageEffect : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UWAV_DamageEffect();
};
