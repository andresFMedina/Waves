// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "WAV_Widget_ActivatableBase.generated.h"

/** Input mode a screen asks CommonUI for while it is the active one. */
UENUM(BlueprintType)
enum class EWAV_WidgetInputMode : uint8
{
	/** No preference: the screen below decides. */
	Default,
	/** Gameplay input only, cursor hidden and captured (HUD). */
	Game,
	/** Gameplay and UI input, cursor visible. */
	GameAndMenu,
	/** UI input only, cursor visible (menus, pop-ups). */
	Menu
};

/**
 * Base of every screen pushed to the primary layout stacks.
 * Tells CommonUI which input mode and mouse capture it needs while active (cursor shown or hidden).
 */
UCLASS(Abstract, BlueprintType, meta=(DisableNativeTick))
class WAVES_API UWAV_Widget_ActivatableBase : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Input")
	EWAV_WidgetInputMode InputMode = EWAV_WidgetInputMode::Default;

	/** Mouse capture while this screen is active. Game mode screens usually capture permanently. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Input")
	EMouseCaptureMode MouseCaptureMode = EMouseCaptureMode::NoCapture;
};
