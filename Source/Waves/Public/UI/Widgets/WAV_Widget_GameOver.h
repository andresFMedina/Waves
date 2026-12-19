// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/Widgets/WAV_Widget_ActivatableBase.h"
#include "WAV_Widget_GameOver.generated.h"

class UCommonButtonBase;
class UTextBlock;
class UWAV_ButtonBase;

/** Game Over screen (GameMenu stack): wave reached, Retry (reloads the level) and Menu (opens MenuLevel). */
UCLASS(Abstract, BlueprintType)
class WAVES_API UWAV_Widget_GameOver : public UWAV_Widget_ActivatableBase
{
	GENERATED_BODY()

public:
	UWAV_Widget_GameOver();

protected:
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	/** Level opened by Retry. Empty = reload the current level. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|UI")
	TSoftObjectPtr<UWorld> RetryLevel;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|UI")
	TSoftObjectPtr<UWorld> MenuLevel;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FText WaveFormat = NSLOCTEXT("Waves", "GameOverWave", "Llegaste a la oleada {Wave}");

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidget))
	TObjectPtr<UWAV_ButtonBase> RetryButton;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidget))
	TObjectPtr<UWAV_ButtonBase> MenuButton;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> WaveText;

private:
	void HandleRetryClicked();
	void HandleMenuClicked();
};
