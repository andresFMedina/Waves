// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widgets/Widget_PrimaryLayout.h"
#include "Utils/FrontendDebugHelper.h"

UCommonActivatableWidgetContainerBase* UWidget_PrimaryLayout::FindWidgetStackByTag(const FGameplayTag& InTag)
{
	checkf(RegisteredWidgetStackMap.Contains(InTag), TEXT("Tag not found %s"), *InTag.ToString());

	return RegisteredWidgetStackMap.FindRef(InTag);
}

void UWidget_PrimaryLayout::RegisterWidgetStack(UPARAM(meta = (Categories = "Frontend.WidgetStack"))FGameplayTag InStackTag, UCommonActivatableWidgetContainerBase* InStack)
{
	if (IsDesignTime()) return;

	if (RegisteredWidgetStackMap.Contains(InStackTag)) return;

	RegisteredWidgetStackMap.Add(InStackTag, InStack);	
}
