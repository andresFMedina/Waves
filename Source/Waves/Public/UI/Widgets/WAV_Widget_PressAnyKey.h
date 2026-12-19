// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UI/Widgets/WAV_Widget_ActivatableBase.h"
#include "WAV_Widget_PressAnyKey.generated.h"

class FWAV_AnyKeyInputProcessor;

/**
 * "Press any key" title screen. While active, any key, mouse button or gamepad button pushes NextWidgetTag
 * onto NextStackTag (the main menu) and deactivates this screen.
 */
UCLASS(Abstract, BlueprintType)
class WAVES_API UWAV_Widget_PressAnyKey : public UWAV_Widget_ActivatableBase
{
	GENERATED_BODY()

public:
	UWAV_Widget_PressAnyKey();

protected:
	virtual void NativeOnActivated() override;
	virtual void NativeOnDeactivated() override;
	virtual void NativeDestruct() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|UI", meta = (Categories = "Frontend.Widget"))
	FGameplayTag NextWidgetTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|UI", meta = (Categories = "Frontend.WidgetStack"))
	FGameplayTag NextStackTag;

private:
	void StartListening();
	void StopListening();
	void HandleAnyKey();
	void Continue();

	TSharedPtr<FWAV_AnyKeyInputProcessor> InputProcessor;
	bool bContinuing = false;
};
