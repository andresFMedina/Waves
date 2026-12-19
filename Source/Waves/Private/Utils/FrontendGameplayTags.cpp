// Fill out your copyright notice in the Description page of Project Settings.


#include "Utils/FrontendGameplayTags.h"


namespace FrontendGameplayTags
{
	namespace WidgetStack
	{
		UE_DEFINE_GAMEPLAY_TAG(Frontend_WidgetStack_Modal, "Frontend.WidgetStack.Modal")
		UE_DEFINE_GAMEPLAY_TAG(Frontend_WidgetStack_GameMenu, "Frontend.WidgetStack.GameMenu")
		UE_DEFINE_GAMEPLAY_TAG(Frontend_WidgetStack_GameHud, "Frontend.WidgetStack.GameHud")
		UE_DEFINE_GAMEPLAY_TAG(Frontend_WidgetStack_Frontend, "Frontend.WidgetStack.Frontend")
	}

	namespace FrontendWidgets
	{
		UE_DEFINE_GAMEPLAY_TAG(Frontend_Widget_PressAnyKeyScreen, "Frontend.Widget.PressAnyKey")
		UE_DEFINE_GAMEPLAY_TAG(Frontend_Widget_MainMenu, "Frontend.Widget.MainMenu")
		UE_DEFINE_GAMEPLAY_TAG(Frontend_Widget_PlayerHUD, "Frontend.Widget.PlayerHUD")
		UE_DEFINE_GAMEPLAY_TAG(Frontend_Widget_UpgradeSelection, "Frontend.Widget.UpgradeSelection")
		UE_DEFINE_GAMEPLAY_TAG(Frontend_Widget_GameOver, "Frontend.Widget.GameOver")
	}
	
}
