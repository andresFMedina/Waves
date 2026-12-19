// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Progression/WAV_UpgradeDataAsset.h"
#include "UI/Widgets/WAV_Widget_ActivatableBase.h"
#include "WAV_Widget_UpgradeSelection.generated.h"

class UCommonButtonBase;
class UPanelWidget;
class UTextBlock;
class UWAV_ProgressionComponent;
class UWAV_UpgradeChoiceButton;

/**
 * Level-up screen (Modal stack), shown while the game is paused by UWAV_ProgressionComponent.
 * Builds one ChoiceButtonClass per current choice inside ChoicesPanel; clicking one calls ChooseUpgrade.
 * Refreshes itself when another queued level offers new choices and deactivates on OnUpgradeSelectionFinished.
 */
UCLASS(Abstract, BlueprintType)
class WAVES_API UWAV_Widget_UpgradeSelection : public UWAV_Widget_ActivatableBase
{
	GENERATED_BODY()

public:
	UWAV_Widget_UpgradeSelection();

protected:
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|UI")
	TSubclassOf<UWAV_UpgradeChoiceButton> ChoiceButtonClass;

	/** Padding around each choice card (horizontal or vertical box slots). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|UI")
	FMargin ChoicePadding = FMargin(16.f, 0.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FText TitleFormat = NSLOCTEXT("Waves", "UpgradeTitle", "¡NIVEL {Level}!");

	/** Shown when more level ups are queued after this one. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FText PendingFormat = NSLOCTEXT("Waves", "UpgradePending", "Mejoras pendientes: {Pending}");

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidget))
	TObjectPtr<UPanelWidget> ChoicesPanel;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> TitleText;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> PendingText;

private:
	UFUNCTION()
	void HandleChoicesReady(const TArray<FWAV_UpgradeChoice>& Choices);

	UFUNCTION()
	void HandleSelectionFinished();

	void HandleChoiceClicked(UCommonButtonBase* Button);
	void BuildChoices(const TArray<FWAV_UpgradeChoice>& Choices);

	TWeakObjectPtr<UWAV_ProgressionComponent> Progression;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UWAV_UpgradeChoiceButton>> ChoiceButtons;
};
