// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "WAV_UpgradeDataAsset.generated.h"

class UGameplayEffect;
class UTexture2D;

/** One upgrade the player can pick when leveling up. */
USTRUCT(BlueprintType)
struct FWAV_UpgradeDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Upgrade")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Upgrade", meta = (MultiLine = "true"))
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Upgrade")
	TSoftObjectPtr<UTexture2D> Icon;

	/** Infinite effect applied to the player when chosen. Each pick applies it again (stacks additively). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Upgrade")
	TSubclassOf<UGameplayEffect> Effect;

	/** Times it can be picked in a run (0 = unlimited). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Upgrade", meta = (ClampMin = "0"))
	int32 MaxPicks = 0;

	/** Disabled upgrades are never offered (e.g. cooldown until phase 4 adds cooldowns). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Upgrade")
	bool bEnabled = true;
};

/** An upgrade offered to the player: its definition plus its index in the pool. */
USTRUCT(BlueprintType)
struct FWAV_UpgradeChoice
{
	GENERATED_BODY()

	/** Index in UWAV_UpgradeDataAsset::Upgrades. */
	UPROPERTY(BlueprintReadOnly, Category = "Waves|Upgrade")
	int32 UpgradeIndex = INDEX_NONE;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|Upgrade")
	FWAV_UpgradeDefinition Definition;

	/** Times this upgrade was already picked before this offer. */
	UPROPERTY(BlueprintReadOnly, Category = "Waves|Upgrade")
	int32 TimesPicked = 0;
};

/** Pool of level-up upgrades. */
UCLASS(BlueprintType)
class WAVES_API UWAV_UpgradeDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Upgrades")
	TArray<FWAV_UpgradeDefinition> Upgrades;

	/** Upgrades offered on each level up (fewer if the pool runs out). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Upgrades", meta = (ClampMin = "1"))
	int32 ChoicesPerLevel = 3;
};
