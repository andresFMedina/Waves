// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WAV_GameMode.generated.h"

class ABaseCharacter;
class AWAV_Enemy;
class AWAV_EnemySpawnPoint;
class UWAV_WaveDataAsset;

UENUM(BlueprintType)
enum class EWAV_WavePhase : uint8
{
	/** Waves not started (or stopped). */
	Idle,
	/** Pause before the next wave. */
	Intermission,
	/** Wave running: enemies are being spawned and/or are alive. */
	InProgress
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FWAV_WaveStarted, int32, WaveNumber, int32, EnemyCount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWAV_WaveCleared, int32, WaveNumber);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWAV_EnemiesRemainingChanged, int32, EnemiesRemaining);

/**
 * Infinite waves: intermission -> spawn the wave's enemies (count and level from WaveData) -> the wave is
 * cleared when all of them die -> intermission again.
 */
UCLASS()
class WAVES_API AWAV_GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AWAV_GameMode();

	UPROPERTY(BlueprintAssignable, Category = "Waves|Waves")
	FWAV_WaveStarted OnWaveStarted;

	UPROPERTY(BlueprintAssignable, Category = "Waves|Waves")
	FWAV_WaveCleared OnWaveCleared;

	/** Enemies of the current wave not yet killed (including those still to spawn). */
	UPROPERTY(BlueprintAssignable, Category = "Waves|Waves")
	FWAV_EnemiesRemainingChanged OnEnemiesRemainingChanged;

	/** Starts the intermission before wave 1. Called on BeginPlay if bAutoStartWaves. */
	UFUNCTION(BlueprintCallable, Category = "Waves|Waves")
	void StartWaves();

	/** Stops spawning and timers (e.g. on Game Over). Alive enemies are left alone. */
	UFUNCTION(BlueprintCallable, Category = "Waves|Waves")
	void StopWaves();

	UFUNCTION(BlueprintPure, Category = "Waves|Waves")
	int32 GetCurrentWave() const { return CurrentWave; }

	UFUNCTION(BlueprintPure, Category = "Waves|Waves")
	int32 GetEnemiesRemaining() const { return EnemiesRemaining; }

	UFUNCTION(BlueprintPure, Category = "Waves|Waves")
	EWAV_WavePhase GetWavePhase() const { return WavePhase; }

	/** Seconds until the next wave starts (0 outside the intermission). */
	UFUNCTION(BlueprintPure, Category = "Waves|Waves")
	float GetTimeUntilNextWave() const;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Waves")
	TObjectPtr<UWAV_WaveDataAsset> WaveData;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Waves")
	bool bAutoStartWaves = true;

	/** Fraction of MaxHealth every living player recovers when a wave is cleared (0 = no heal). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Waves", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float WaveClearHealFraction = 0.4f;

private:
	void HealPlayers(float Fraction) const;

	void StartIntermission(float Duration);
	void StartNextWave();
	void SpawnNextEnemy();
	AWAV_Enemy* SpawnEnemy(TSubclassOf<AWAV_Enemy> EnemyClass, int32 Level);
	void RemoveEnemy(AActor* Enemy);
	void SetEnemiesRemaining(int32 NewValue);
	void CheckWaveCleared();

	UFUNCTION()
	void HandleEnemyDeath(ABaseCharacter* DeadCharacter);

	UFUNCTION()
	void HandleEnemyDestroyed(AActor* DestroyedActor);

	UPROPERTY()
	TArray<TObjectPtr<AWAV_EnemySpawnPoint>> SpawnPoints;

	/** Enemies of the current wave that are alive. */
	TSet<TWeakObjectPtr<AActor>> AliveEnemies;

	EWAV_WavePhase WavePhase = EWAV_WavePhase::Idle;
	int32 CurrentWave = 0;
	int32 CurrentWaveLevel = 1;
	int32 EnemiesToSpawn = 0;
	int32 EnemiesRemaining = 0;
	int32 SpawnedThisWave = 0;
	int32 LastSpawnPointIndex = INDEX_NONE;

	FRandomStream RandomStream;
	FTimerHandle WaveTimerHandle;
	FTimerHandle SpawnTimerHandle;
};
