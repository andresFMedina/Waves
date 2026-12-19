// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Blueprint/UserWidget.h"
#include "WAV_CooldownWidget.generated.h"

class UProgressBar;
class UTextBlock;

/**
 * One ability slot of the HUD: name, key hint and the cooldown of the owning player's ability with AbilityTag
 * (UWAV_BlueprintLibrary::GetAbilityCooldown). CooldownBar empties as the cooldown runs out; CooldownText shows the seconds left.
 */
UCLASS()
class WAVES_API UWAV_CooldownWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Waves|UI")
	bool IsOnCooldown() const { return bOnCooldown; }

protected:
	virtual void NativePreConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** Ability asset tag, e.g. WavesTags.WavesAbilities.Dodge. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI", meta = (Categories = "WavesTags.WavesAbilities"))
	FGameplayTag AbilityTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FText AbilityName;

	/** Input shown on the slot (e.g. "Q"). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FText KeyHint;

	/** Called when the ability goes on cooldown or becomes ready. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Waves|UI")
	void OnCooldownStateChanged(bool bIsOnCooldown);

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> CooldownBar;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> CooldownText;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> NameText;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> KeyText;

private:
	void ApplyState(bool bNowOnCooldown, float TimeRemaining, float Duration);

	bool bOnCooldown = false;
	bool bInitialized = false;
};
