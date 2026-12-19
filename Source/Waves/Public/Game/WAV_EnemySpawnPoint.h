// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WAV_EnemySpawnPoint.generated.h"

class UArrowComponent;
class UBillboardComponent;
class AWAV_Enemy;

/** Place in the level on the floor: the wave game mode spawns enemies around these points. */
UCLASS()
class WAVES_API AWAV_EnemySpawnPoint : public AActor
{
	GENERATED_BODY()

public:
	AWAV_EnemySpawnPoint();

	/** Enemies appear at a random point within this radius (cm) around the actor. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Spawn", meta = (ClampMin = "0.0"))
	float SpawnRadius = 150.f;

	/** Spawn transform for EnemyClass: random point in SpawnRadius, raised by the capsule half height, facing the arrow. */
	UFUNCTION(BlueprintPure, Category = "Waves|Spawn")
	FTransform GetSpawnTransform(TSubclassOf<AWAV_Enemy> EnemyClass) const;

private:
	UPROPERTY(VisibleAnywhere, Category = "Waves|Spawn")
	TObjectPtr<USceneComponent> SceneRoot;

#if WITH_EDITORONLY_DATA
	UPROPERTY(VisibleAnywhere, Category = "Waves|Spawn")
	TObjectPtr<UArrowComponent> Arrow;

	UPROPERTY(VisibleAnywhere, Category = "Waves|Spawn")
	TObjectPtr<UBillboardComponent> Billboard;
#endif
};
