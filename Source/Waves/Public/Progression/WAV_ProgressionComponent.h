// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Progression/WAV_UpgradeDataAsset.h"
#include "WAV_ProgressionComponent.generated.h"

class UAbilitySystemComponent;
struct FOnAttributeChangeData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FWAV_LevelUp, int32, NewLevel, int32, PendingLevelUps);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWAV_UpgradeChoicesReady, const TArray<FWAV_UpgradeChoice>&, Choices);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWAV_UpgradeChosen, const FWAV_UpgradeChoice&, Choice);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FWAV_UpgradeSelectionFinished);

/**
 * Level-up flow of the player. Lives on AWAV_PlayerState, next to the ability system.
 *
 * Every Level gained (UWAV_PlayerAttributeSet) is queued. For each queued level the game is paused and
 * UpgradeData->ChoicesPerLevel distinct random upgrades are offered (OnUpgradeChoicesReady). ChooseUpgrade applies
 * the chosen infinite effect; the next queued level is offered right away, and once the queue is empty the game resumes.
 *
 * The game is paused with SetGamePaused rather than time dilation: it freezes everything (AI, timers, projectiles,
 * wave spawning, abilities) with no residual movement, and CommonUI widgets keep receiving input while paused.
 */
UCLASS(ClassGroup = (Waves), meta = (BlueprintSpawnableComponent))
class WAVES_API UWAV_ProgressionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWAV_ProgressionComponent();

	/** Finds the progression component from the player's pawn, controller or player state. */
	UFUNCTION(BlueprintPure, Category = "Waves|Progression", meta = (DefaultToSelf = "Actor"))
	static UWAV_ProgressionComponent* FindProgressionComponent(const AActor* Actor);

	/** Broadcast once per level gained (also when several are gained at once). */
	UPROPERTY(BlueprintAssignable, Category = "Waves|Progression")
	FWAV_LevelUp OnLevelUp;

	/** The game is paused and these upgrades are waiting for ChooseUpgrade. */
	UPROPERTY(BlueprintAssignable, Category = "Waves|Progression")
	FWAV_UpgradeChoicesReady OnUpgradeChoicesReady;

	UPROPERTY(BlueprintAssignable, Category = "Waves|Progression")
	FWAV_UpgradeChosen OnUpgradeChosen;

	/** No more queued level ups: the game resumes. */
	UPROPERTY(BlueprintAssignable, Category = "Waves|Progression")
	FWAV_UpgradeSelectionFinished OnUpgradeSelectionFinished;

	/** Applies the upgrade at ChoiceIndex of the current choices (0-based). Returns false if there is no such choice. */
	UFUNCTION(BlueprintCallable, Category = "Waves|Progression")
	bool ChooseUpgrade(int32 ChoiceIndex);

	UFUNCTION(BlueprintPure, Category = "Waves|Progression")
	const TArray<FWAV_UpgradeChoice>& GetCurrentChoices() const { return CurrentChoices; }

	UFUNCTION(BlueprintPure, Category = "Waves|Progression")
	bool IsChoosingUpgrade() const { return bChoosingUpgrade; }

	/** Level ups not resolved yet (including the one being chosen). */
	UFUNCTION(BlueprintPure, Category = "Waves|Progression")
	int32 GetPendingLevelUps() const { return PendingLevelUps; }

	UFUNCTION(BlueprintPure, Category = "Waves|Progression")
	int32 GetPlayerLevel() const;

	/** Times the upgrade UpgradeIndex (index in UpgradeData) was picked. */
	UFUNCTION(BlueprintPure, Category = "Waves|Progression")
	int32 GetUpgradePickCount(int32 UpgradeIndex) const { return PickCounts.FindRef(UpgradeIndex); }

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Progression")
	TObjectPtr<UWAV_UpgradeDataAsset> UpgradeData;

	/** Pause the game while an upgrade is being chosen. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Progression")
	bool bPauseWhileChoosing = true;

	/** Debug aid: also lists the choices as on-screen messages (the level-up screen is UWAV_Widget_UpgradeSelection). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Progression|Debug")
	bool bPrintChoicesOnScreen = false;

private:
	UAbilitySystemComponent* GetAbilitySystemComponent() const;
	void OnLevelChanged(const FOnAttributeChangeData& Data);
	void OfferNextLevelUp();
	TArray<FWAV_UpgradeChoice> RollChoices() const;
	void SetPaused(bool bPaused);
	void PrintChoices() const;
	void ClearPrintedChoices() const;

	TArray<FWAV_UpgradeChoice> CurrentChoices;
	TMap<int32, int32> PickCounts;
	int32 PendingLevelUps = 0;
	bool bChoosingUpgrade = false;
	bool bPausedByUs = false;
	FDelegateHandle LevelChangedHandle;
};
