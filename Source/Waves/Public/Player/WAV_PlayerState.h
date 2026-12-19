// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "WAV_PlayerState.generated.h"

class UAttributeSet;
class UWAV_ProgressionComponent;

UCLASS()
class WAVES_API AWAV_PlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AWAV_PlayerState();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	UAttributeSet* GetAttributeSet() const { return AttributeSet; }

	UFUNCTION(BlueprintPure, Category="Waves|Progression")
	UWAV_ProgressionComponent* GetProgressionComponent() const { return ProgressionComponent; }

private:
	/** Level ups and upgrade choices. Set its UpgradeData in BP_WAV_PlayerState. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Waves|Progression", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UWAV_ProgressionComponent> ProgressionComponent;

	UPROPERTY(VisibleAnywhere, Category="Waves|Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, Category="Waves|Abilities")
	TObjectPtr<UAttributeSet>AttributeSet;
};
