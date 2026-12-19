// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widgets/WAV_Widget_ActivatableBase.h"

TOptional<FUIInputConfig> UWAV_Widget_ActivatableBase::GetDesiredInputConfig() const
{
	switch (InputMode)
	{
	case EWAV_WidgetInputMode::Game:
		return FUIInputConfig(ECommonInputMode::Game, MouseCaptureMode);
	case EWAV_WidgetInputMode::GameAndMenu:
		return FUIInputConfig(ECommonInputMode::All, MouseCaptureMode, false);
	case EWAV_WidgetInputMode::Menu:
		return FUIInputConfig(ECommonInputMode::Menu, MouseCaptureMode, false);
	case EWAV_WidgetInputMode::Default:
	default:
		return Super::GetDesiredInputConfig();
	}
}
