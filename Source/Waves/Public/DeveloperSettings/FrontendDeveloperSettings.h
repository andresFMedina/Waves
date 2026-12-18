// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DeveloperSettings.h"
#include "FrontendDeveloperSettings.generated.h"

class UWAV_Widget_ActivatableBase;
/**
 * 
 */
UCLASS(Config = Game,DefaultConfig, meta=(DisplayName = "Frontend Settings"))
class WAVES_API UFrontendDeveloperSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UPROPERTY(Config, EditAnywhere, Category = "Widget Reference", meta =(ForceInlineRow, Categories = "Frontend.Widget"))
	TMap<FGameplayTag, TSoftClassPtr<UWAV_Widget_ActivatableBase>> FrontendWidgetMap;
};
