// Fill out your copyright notice in the Description page of Project Settings.

#include "Feedback/WAV_HitCameraShake.h"

#include "Shakes/PerlinNoiseCameraShakePattern.h"

UWAV_HitCameraShake::UWAV_HitCameraShake(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bSingleInstance = true;

	UPerlinNoiseCameraShakePattern* Pattern = Cast<UPerlinNoiseCameraShakePattern>(GetRootShakePattern());
	if (!Pattern) return;

	Pattern->Duration = 0.2f;
	Pattern->BlendInTime = 0.02f;
	Pattern->BlendOutTime = 0.12f;

	Pattern->LocationAmplitudeMultiplier = 1.f;
	Pattern->LocationFrequencyMultiplier = 1.f;
	Pattern->X.Amplitude = 2.f; Pattern->X.Frequency = 40.f;
	Pattern->Y.Amplitude = 2.f; Pattern->Y.Frequency = 40.f;
	Pattern->Z.Amplitude = 3.f; Pattern->Z.Frequency = 45.f;

	Pattern->RotationAmplitudeMultiplier = 1.f;
	Pattern->RotationFrequencyMultiplier = 1.f;
	Pattern->Pitch.Amplitude = 0.8f; Pattern->Pitch.Frequency = 35.f;
	Pattern->Yaw.Amplitude = 0.8f; Pattern->Yaw.Frequency = 35.f;
	Pattern->Roll.Amplitude = 0.5f; Pattern->Roll.Frequency = 30.f;
	Pattern->FOV.Amplitude = 0.f; Pattern->FOV.Frequency = 0.f;
}
