// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GameplayTagContainer.h"
#include "Progression/WAV_UpgradeDataAsset.h"
#include "WAV_HUD.generated.h"

class ABaseCharacter;
class UWidget_PrimaryLayout;

/**
 * In-game UI manager. Creates the CommonUI primary layout, pushes the HUD screen and opens the level-up screen
 * (UWAV_ProgressionComponent::OnUpgradeChoicesReady) and the Game Over screen (death of the player's pawn).
 * Screens are mapped to tags in Frontend Settings (Frontend.Widget.*).
 */
UCLASS()
class WAVES_API AWAV_HUD : public AHUD
{
	GENERATED_BODY()

public:
	AWAV_HUD();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditDefaultsOnly, Category = "Waves|UI")
	TSubclassOf<UWidget_PrimaryLayout> PrimaryLayoutClass;

	UPROPERTY(EditDefaultsOnly, Category = "Waves|UI", meta = (Categories = "Frontend.Widget"))
	FGameplayTag HUDWidgetTag;

	UPROPERTY(EditDefaultsOnly, Category = "Waves|UI", meta = (Categories = "Frontend.Widget"))
	FGameplayTag UpgradeWidgetTag;

	UPROPERTY(EditDefaultsOnly, Category = "Waves|UI", meta = (Categories = "Frontend.Widget"))
	FGameplayTag GameOverWidgetTag;

	/** Seconds between the player's death and the Game Over screen (lets the death animation play). */
	UPROPERTY(EditDefaultsOnly, Category = "Waves|UI", meta = (ClampMin = "0.0"))
	float GameOverDelay = 2.f;

	/** Stop spawning waves when the player dies. */
	UPROPERTY(EditDefaultsOnly, Category = "Waves|UI")
	bool bStopWavesOnPlayerDeath = true;

private:
	UFUNCTION()
	void HandlePossessedPawnChanged(APawn* OldPawn, APawn* NewPawn);

	UFUNCTION()
	void HandlePawnDeath(ABaseCharacter* DeadCharacter);

	UFUNCTION()
	void HandleUpgradeChoicesReady(const TArray<FWAV_UpgradeChoice>& Choices);

	void ShowGameOver();

	UPROPERTY(Transient)
	TObjectPtr<UWidget_PrimaryLayout> PrimaryLayout;

	TWeakObjectPtr<ABaseCharacter> WatchedCharacter;
	bool bUpgradeScreenOpen = false;
	bool bGameOverShown = false;
	FTimerHandle GameOverTimerHandle;
};
