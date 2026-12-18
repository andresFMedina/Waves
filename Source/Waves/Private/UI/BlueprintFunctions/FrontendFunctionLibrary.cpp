// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/BlueprintFunctions/FrontendFunctionLibrary.h"

#include "DeveloperSettings/FrontendDeveloperSettings.h"

TSoftClassPtr<UWAV_Widget_ActivatableBase> UFrontendFunctionLibrary::GetWidgetByGameplayTag(
	UPARAM(meta=(Categories="Frontend.Widget")) FGameplayTag InWidgetGameplayTag)
{
	const UFrontendDeveloperSettings* FrontendDeveloperSettings = GetDefault<UFrontendDeveloperSettings>();
	checkf(FrontendDeveloperSettings->FrontendWidgetMap.Contains(InWidgetGameplayTag), TEXT("Could not find gameplay tag: %s"), *InWidgetGameplayTag.ToString());

	return FrontendDeveloperSettings->FrontendWidgetMap[InWidgetGameplayTag];
	
}
