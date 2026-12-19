// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Blueprint/UserWidget.h"
#include "WAV_AttributeWidget.generated.h"

class UAbilitySystemComponent;
class UProgressBar;
class UTextBlock;
struct FOnAttributeChangeData;

/**
 * Shows one gameplay attribute (and optionally its max), e.g. Health / MaxHealth or CurrentExperience / ExperienceForNextLevel.
 *
 * By default it binds itself to the owning player's ability system (it waits until the player state and pawn exist).
 * Call BindToActor / BindToAbilitySystem to show another actor (e.g. an enemy health bar).
 * Fills the optional AttributeBar (Value / Max) and ValueText (ValueFormat), and calls OnAttributeChanged for extra visuals.
 */
UCLASS()
class WAVES_API UWAV_AttributeWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Waves|UI")
	void BindToAbilitySystem(UAbilitySystemComponent* InAbilitySystem);

	/** Binds to Actor's ability system (pawn, player state, or anything implementing IAbilitySystemInterface). */
	UFUNCTION(BlueprintCallable, Category = "Waves|UI")
	void BindToActor(AActor* Actor);

	UFUNCTION(BlueprintPure, Category = "Waves|UI")
	float GetValue() const { return CurrentValue; }

	UFUNCTION(BlueprintPure, Category = "Waves|UI")
	float GetMaxValue() const { return CurrentMaxValue; }

	/** Attribute shown. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FGameplayAttribute Attribute;

	/** Optional maximum (bar percent = Attribute / MaxAttribute). Leave empty for a plain number. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FGameplayAttribute MaxAttribute;

	/** Bind to the owning player's ability system on construct. Disable for widgets bound by hand (enemy bars). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	bool bBindToOwningPlayer = true;

	/** ValueText format. {Value} and {Max} are replaced (rounded down). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FText ValueFormat = NSLOCTEXT("Waves", "AttributeValueFormat", "{Value} / {Max}");

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	/** Called whenever the value or the max changes (Max is -1 without MaxAttribute). */
	UFUNCTION(BlueprintImplementableEvent, Category = "Waves|UI", meta = (DisplayName = "OnAttributeChanged"))
	void BP_OnAttributeChanged(float NewValue, float NewMaxValue);

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> AttributeBar;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> ValueText;

private:
	void TryBindToOwningPlayer();
	void Unbind();
	void OnAttributeValueChanged(const FOnAttributeChangeData& Data);
	void RefreshFromAbilitySystem();
	void UpdateVisuals();

	TWeakObjectPtr<UAbilitySystemComponent> BoundAbilitySystem;
	FDelegateHandle ValueChangedHandle;
	FDelegateHandle MaxChangedHandle;
	FTimerHandle RetryBindTimerHandle;
	float CurrentValue = 0.f;
	float CurrentMaxValue = -1.f;
};
