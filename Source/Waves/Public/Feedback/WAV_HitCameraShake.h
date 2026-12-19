// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Shakes/DefaultCameraShakeBase.h"
#include "WAV_HitCameraShake.generated.h"

/**
 * Short perlin-noise shake (0.2 s) used as hit feedback. Scale it when starting it:
 * Aurora uses a small scale for the hits she lands and a bigger one for the hits she takes.
 */
UCLASS()
class WAVES_API UWAV_HitCameraShake : public UDefaultCameraShakeBase
{
	GENERATED_BODY()

public:
	UWAV_HitCameraShake(const FObjectInitializer& ObjectInitializer);
};
