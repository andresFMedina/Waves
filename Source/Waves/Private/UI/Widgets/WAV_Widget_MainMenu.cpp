// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widgets/WAV_Widget_MainMenu.h"

#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UI/Widgets/WAV_ButtonBase.h"

UWAV_Widget_MainMenu::UWAV_Widget_MainMenu()
{
	InputMode = EWAV_WidgetInputMode::Menu;
	MouseCaptureMode = EMouseCaptureMode::NoCapture;
}

void UWAV_Widget_MainMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (PlayButton)
	{
		PlayButton->OnClicked().AddUObject(this, &ThisClass::HandlePlayClicked);
	}
	if (QuitButton)
	{
		QuitButton->OnClicked().AddUObject(this, &ThisClass::HandleQuitClicked);
	}
}

UWidget* UWAV_Widget_MainMenu::NativeGetDesiredFocusTarget() const
{
	return PlayButton ? PlayButton.Get() : Super::NativeGetDesiredFocusTarget();
}

void UWAV_Widget_MainMenu::HandlePlayClicked()
{
	if (!GameLevel.IsNull())
	{
		UGameplayStatics::OpenLevelBySoftObjectPtr(this, GameLevel);
	}
}

void UWAV_Widget_MainMenu::HandleQuitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
