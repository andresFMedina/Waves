// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "FrontendFunctionLibrary.generated.h"

class UWAV_Widget_ActivatableBase;
/**
 * 
 */
UCLASS()
class WAVES_API UFrontendFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Frontend Blueprint Library")
	static TSoftClassPtr<UWAV_Widget_ActivatableBase> GetWidgetByGameplayTag(UPARAM(meta=(Categories="Frontend.Widget")) FGameplayTag InWidgetGameplayTag);
};
