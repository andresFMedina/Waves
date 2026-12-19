// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/Widgets/WAV_Widget_ActivatableBase.h"
#include "WAV_Widget_PlayerHUD.generated.h"

class AWAV_GameMode;
class UTextBlock;

/**
 * In-game HUD screen (GameHud stack). Health, XP, level and cooldowns are child widgets
 * (UWAV_AttributeWidget / UWAV_CooldownWidget); this class fills the wave texts from AWAV_GameMode.
 */
UCLASS(Abstract, BlueprintType)
class WAVES_API UWAV_Widget_PlayerHUD : public UWAV_Widget_ActivatableBase
{
	GENERATED_BODY()

public:
	UWAV_Widget_PlayerHUD();

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FText WaveFormat = NSLOCTEXT("Waves", "HUDWave", "OLEADA {Wave}");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FText BeforeFirstWaveText = NSLOCTEXT("Waves", "HUDGetReady", "PREPÁRATE");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FText EnemiesFormat = NSLOCTEXT("Waves", "HUDEnemies", "Enemigos restantes: {Remaining}");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FText CountdownFormat = NSLOCTEXT("Waves", "HUDCountdown", "Siguiente oleada en {Seconds}");

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> WaveText;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> EnemiesText;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> CountdownText;

private:
	UFUNCTION()
	void HandleWaveStarted(int32 WaveNumber, int32 EnemyCount);

	UFUNCTION()
	void HandleWaveCleared(int32 WaveNumber);

	UFUNCTION()
	void HandleEnemiesRemainingChanged(int32 EnemiesRemaining);

	void RefreshAll();
	void RefreshCountdown();

	TWeakObjectPtr<AWAV_GameMode> GameMode;
	FTimerHandle CountdownTimerHandle;
};
