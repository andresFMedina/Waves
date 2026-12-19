// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WAV_GameMode.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/WAV_BaseAttributeSet.h"
#include "Character/WAV_Enemy.h"
#include "GameFramework/PlayerController.h"
#include "EngineUtils.h"
#include "Game/WAV_EnemySpawnPoint.h"
#include "Game/WAV_WaveDataAsset.h"
#include "TimerManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogWavesGameMode, Log, All);

AWAV_GameMode::AWAV_GameMode()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AWAV_GameMode::BeginPlay()
{
	Super::BeginPlay();

	RandomStream.GenerateNewSeed();

	for (TActorIterator<AWAV_EnemySpawnPoint> It(GetWorld()); It; ++It)
	{
		SpawnPoints.Add(*It);
	}

	if (bAutoStartWaves)
	{
		StartWaves();
	}
}

void AWAV_GameMode::StartWaves()
{
	if (WavePhase != EWAV_WavePhase::Idle) return;

	if (!WaveData)
	{
		UE_LOG(LogWavesGameMode, Error, TEXT("%s: WaveData is not set, waves will not start."), *GetName());
		return;
	}
	if (SpawnPoints.IsEmpty())
	{
		UE_LOG(LogWavesGameMode, Error, TEXT("%s: no AWAV_EnemySpawnPoint in the level, waves will not start."), *GetName());
		return;
	}

	StartIntermission(WaveData->FirstWaveDelay);
}

void AWAV_GameMode::StopWaves()
{
	GetWorldTimerManager().ClearTimer(WaveTimerHandle);
	GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
	EnemiesToSpawn = 0;
	WavePhase = EWAV_WavePhase::Idle;
}

float AWAV_GameMode::GetTimeUntilNextWave() const
{
	if (WavePhase != EWAV_WavePhase::Intermission) return 0.f;
	return FMath::Max(0.f, GetWorldTimerManager().GetTimerRemaining(WaveTimerHandle));
}

void AWAV_GameMode::StartIntermission(float Duration)
{
	WavePhase = EWAV_WavePhase::Intermission;

	if (Duration <= 0.f)
	{
		StartNextWave();
		return;
	}
	GetWorldTimerManager().SetTimer(WaveTimerHandle, this, &ThisClass::StartNextWave, Duration, false);
}

void AWAV_GameMode::StartNextWave()
{
	if (!WaveData) return;

	++CurrentWave;
	CurrentWaveLevel = WaveData->GetEnemyLevel(CurrentWave);
	EnemiesToSpawn = WaveData->GetEnemyCount(CurrentWave);
	AliveEnemies.Reset();
	SpawnedThisWave = 0;
	WavePhase = EWAV_WavePhase::InProgress;

	UE_LOG(LogWavesGameMode, Log, TEXT("Wave %d started: %d enemies, level %d."), CurrentWave, EnemiesToSpawn, CurrentWaveLevel);

	OnWaveStarted.Broadcast(CurrentWave, EnemiesToSpawn);
	SetEnemiesRemaining(EnemiesToSpawn);

	SpawnNextEnemy();
	if (EnemiesToSpawn > 0)
	{
		const float Interval = FMath::Max(WaveData->SpawnInterval, 0.01f);
		GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &ThisClass::SpawnNextEnemy, Interval, true);
	}
}

void AWAV_GameMode::SpawnNextEnemy()
{
	if (WavePhase != EWAV_WavePhase::InProgress || EnemiesToSpawn <= 0)
	{
		GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
		return;
	}

	--EnemiesToSpawn;

	const TSubclassOf<AWAV_Enemy> EnemyClass = WaveData->PickEnemyClass(CurrentWave, RandomStream);
	AWAV_Enemy* Enemy = EnemyClass ? SpawnEnemy(EnemyClass, CurrentWaveLevel) : nullptr;
	if (Enemy)
	{
		AliveEnemies.Add(Enemy);
		++SpawnedThisWave;
	}
	else
	{
		UE_LOG(LogWavesGameMode, Warning, TEXT("Wave %d: could not spawn an enemy (class %s)."), CurrentWave, *GetNameSafe(EnemyClass));
	}

	if (EnemiesToSpawn <= 0)
	{
		GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
	}

	SetEnemiesRemaining(EnemiesToSpawn + AliveEnemies.Num());
	CheckWaveCleared();
}

AWAV_Enemy* AWAV_GameMode::SpawnEnemy(TSubclassOf<AWAV_Enemy> EnemyClass, int32 Level)
{
	// Remove spawn points destroyed at runtime.
	SpawnPoints.RemoveAll([](const TObjectPtr<AWAV_EnemySpawnPoint>& Point) { return !IsValid(Point); });
	if (SpawnPoints.IsEmpty()) return nullptr;

	// Random spawn point, avoiding the previous one when possible.
	int32 Index = RandomStream.RandRange(0, SpawnPoints.Num() - 1);
	if (SpawnPoints.Num() > 1 && Index == LastSpawnPointIndex)
	{
		Index = (Index + 1) % SpawnPoints.Num();
	}
	LastSpawnPointIndex = Index;

	const FTransform SpawnTransform = SpawnPoints[Index]->GetSpawnTransform(EnemyClass);

	AWAV_Enemy* Enemy = GetWorld()->SpawnActorDeferred<AWAV_Enemy>(EnemyClass, SpawnTransform, nullptr, nullptr,
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn);
	if (!Enemy) return nullptr;

	// Applied before BeginPlay, where the enemy initializes its attributes and starts its AI ability.
	Enemy->SetCharacterLevel(static_cast<float>(Level));
	Enemy->AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	Enemy->FinishSpawning(SpawnTransform);

	if (!IsValid(Enemy)) return nullptr;

	Enemy->OnDeath.AddDynamic(this, &ThisClass::HandleEnemyDeath);
	Enemy->OnDestroyed.AddDynamic(this, &ThisClass::HandleEnemyDestroyed);
	return Enemy;
}

void AWAV_GameMode::HandleEnemyDeath(ABaseCharacter* DeadCharacter)
{
	RemoveEnemy(DeadCharacter);
}

void AWAV_GameMode::HandleEnemyDestroyed(AActor* DestroyedActor)
{
	// Covers enemies removed without dying (e.g. fell out of the world).
	RemoveEnemy(DestroyedActor);
}

void AWAV_GameMode::RemoveEnemy(AActor* Enemy)
{
	if (WavePhase != EWAV_WavePhase::InProgress) return;
	if (AliveEnemies.Remove(Enemy) == 0) return;

	SetEnemiesRemaining(EnemiesToSpawn + AliveEnemies.Num());
	CheckWaveCleared();
}

void AWAV_GameMode::SetEnemiesRemaining(int32 NewValue)
{
	if (NewValue == EnemiesRemaining) return;
	EnemiesRemaining = NewValue;
	OnEnemiesRemainingChanged.Broadcast(EnemiesRemaining);
}

void AWAV_GameMode::CheckWaveCleared()
{
	if (WavePhase != EWAV_WavePhase::InProgress || EnemiesToSpawn > 0 || !AliveEnemies.IsEmpty()) return;

	if (SpawnedThisWave == 0)
	{
		// Nothing could spawn: stop instead of looping through empty waves.
		UE_LOG(LogWavesGameMode, Error, TEXT("Wave %d spawned no enemies (check WaveData and spawn points). Waves stopped."), CurrentWave);
		StopWaves();
		return;
	}

	UE_LOG(LogWavesGameMode, Log, TEXT("Wave %d cleared."), CurrentWave);

	HealPlayers(WaveClearHealFraction);
	OnWaveCleared.Broadcast(CurrentWave);
	StartIntermission(WaveData ? WaveData->TimeBetweenWaves : 0.f);
}

void AWAV_GameMode::HealPlayers(float Fraction) const
{
	if (Fraction <= 0.f) return;

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		const APlayerController* PC = It->Get();
		ABaseCharacter* PlayerCharacter = PC ? Cast<ABaseCharacter>(PC->GetPawn()) : nullptr;
		if (!PlayerCharacter || !PlayerCharacter->IsAlive()) continue;

		UAbilitySystemComponent* ASC = PlayerCharacter->GetAbilitySystemComponent();
		if (!ASC || !ASC->HasAttributeSetForAttribute(UWAV_BaseAttributeSet::GetMaxHealthAttribute())) continue;

		// ApplyModToAttribute skips PostGameplayEffectExecute (and its clamp): never heal above MaxHealth.
		const float MaxHealth = ASC->GetNumericAttribute(UWAV_BaseAttributeSet::GetMaxHealthAttribute());
		const float Health = ASC->GetNumericAttribute(UWAV_BaseAttributeSet::GetHealthAttribute());
		const float HealAmount = FMath::Min(MaxHealth * Fraction, MaxHealth - Health);
		if (HealAmount <= 0.f) continue;
		ASC->ApplyModToAttribute(UWAV_BaseAttributeSet::GetHealthAttribute(), EGameplayModOp::Additive, HealAmount);
	}
}
