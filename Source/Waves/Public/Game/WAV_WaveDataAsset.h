// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "WAV_WaveDataAsset.generated.h"

class AWAV_Enemy;
class UCurveFloat;

/** One enemy type that waves can spawn. */
USTRUCT(BlueprintType)
struct FWAV_WaveEnemyEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves")
	TSubclassOf<AWAV_Enemy> EnemyClass;

	/** Relative chance of being picked among the entries available in a wave. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves", meta = (ClampMin = "0.0"))
	float Weight = 1.f;

	/** First wave (1-based) in which this enemy can appear. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves", meta = (ClampMin = "1"))
	int32 MinWave = 1;
};

/**
 * Describes the infinite wave progression: which enemies can spawn, how many and at which level.
 * Curves are evaluated with X = wave number (1-based). Past the last key a curve keeps its extrapolation,
 * so set the post-infinity extrapolation to Linear for endless scaling.
 */
UCLASS(BlueprintType)
class WAVES_API UWAV_WaveDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Enemies")
	TArray<FWAV_WaveEnemyEntry> Enemies;

	/** Enemies spawned in a wave (X = wave). If empty: 2 + wave. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Scaling")
	TObjectPtr<UCurveFloat> EnemyCountCurve;

	/** Level of the enemies' InitAttributesEffect (X = wave). If empty: the wave number. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Scaling")
	TObjectPtr<UCurveFloat> EnemyLevelCurve;

	/** Seconds before the first wave. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Timing", meta = (ClampMin = "0.0"))
	float FirstWaveDelay = 3.f;

	/** Seconds of pause after a wave is cleared. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Timing", meta = (ClampMin = "0.0"))
	float TimeBetweenWaves = 5.f;

	/** Seconds between two consecutive spawns inside a wave. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Timing", meta = (ClampMin = "0.0"))
	float SpawnInterval = 0.5f;

	UFUNCTION(BlueprintPure, Category = "Waves")
	int32 GetEnemyCount(int32 Wave) const;

	UFUNCTION(BlueprintPure, Category = "Waves")
	int32 GetEnemyLevel(int32 Wave) const;

	/** Weighted random pick among the entries whose MinWave <= Wave. Null if none qualifies. */
	TSubclassOf<AWAV_Enemy> PickEnemyClass(int32 Wave, const FRandomStream& Stream) const;
};
