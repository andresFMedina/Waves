// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Progression/WAV_UpgradeDataAsset.h"
#include "UI/Widgets/WAV_ButtonBase.h"
#include "WAV_UpgradeChoiceButton.generated.h"

class UImage;

/** One card of the level-up screen: name, description, icon (hidden when the upgrade has none) and times picked. */
UCLASS(Abstract, BlueprintType)
class WAVES_API UWAV_UpgradeChoiceButton : public UWAV_ButtonBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Waves|UI")
	void SetChoice(const FWAV_UpgradeChoice& InChoice, int32 InChoiceIndex);

	UFUNCTION(BlueprintPure, Category = "Waves|UI")
	int32 GetChoiceIndex() const { return ChoiceIndex; }

protected:
	/** Called after SetChoice, for extra visuals. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Waves|UI")
	void OnChoiceSet(const FWAV_UpgradeChoice& InChoice);

	/** PicksText format; hidden while the upgrade was never picked. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FText PicksFormat = NSLOCTEXT("Waves", "UpgradePicks", "Nivel actual: {Picks}");

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> NameText;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> DescriptionText;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> PicksText;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UImage> IconImage;

private:
	int32 ChoiceIndex = INDEX_NONE;
};
