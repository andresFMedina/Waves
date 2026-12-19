// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace FrontendGameplayTags
{
	namespace WidgetStack
	{
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_WidgetStack_Modal)
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_WidgetStack_GameMenu)
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_WidgetStack_GameHud)
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_WidgetStack_Frontend)
	}

	namespace FrontendWidgets
	{
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_Widget_PressAnyKeyScreen)
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_Widget_MainMenu)
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_Widget_PlayerHUD)
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_Widget_UpgradeSelection)
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Frontend_Widget_GameOver)
	}
	
}
