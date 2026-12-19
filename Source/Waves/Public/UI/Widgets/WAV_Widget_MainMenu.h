// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/Widgets/WAV_Widget_ActivatableBase.h"
#include "WAV_Widget_MainMenu.generated.h"

class UWAV_ButtonBase;

/** Main menu (Frontend stack of MainMenuMap): Play opens GameLevel, Quit exits the game. */
UCLASS(Abstract, BlueprintType)
class WAVES_API UWAV_Widget_MainMenu : public UWAV_Widget_ActivatableBase
{
	GENERATED_BODY()

public:
	UWAV_Widget_MainMenu();

protected:
	virtual void NativeOnInitialized() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|UI")
	TSoftObjectPtr<UWorld> GameLevel;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidget))
	TObjectPtr<UWAV_ButtonBase> PlayButton;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidget))
	TObjectPtr<UWAV_ButtonBase> QuitButton;

private:
	void HandlePlayClicked();
	void HandleQuitClicked();
};
