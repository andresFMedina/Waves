// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WAV_AttributeWidget.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "TimerManager.h"

void UWAV_AttributeWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UpdateVisuals();
	if (bBindToOwningPlayer && !BoundAbilitySystem.IsValid())
	{
		TryBindToOwningPlayer();
	}
}

void UWAV_AttributeWidget::NativeDestruct()
{
	if (const UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(RetryBindTimerHandle);
	}
	// Hand-bound widgets (enemy health bars) are destructed/constructed again when their widget component is
	// hidden and shown, and nobody would bind them again: keep their subscription (the delegate is weak).
	// Widgets bound to the owning player rebind themselves in NativeConstruct.
	if (bBindToOwningPlayer)
	{
		Unbind();
	}
	Super::NativeDestruct();
}

void UWAV_AttributeWidget::TryBindToOwningPlayer()
{
	// The player's ability system lives on its player state; fall back to the pawn for other setups.
	if (const APlayerController* PC = GetOwningPlayer())
	{
		UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(PC->PlayerState);
		if (!ASC)
		{
			ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(PC->GetPawn());
		}
		if (ASC)
		{
			BindToAbilitySystem(ASC);
			return;
		}
	}

	// Player state / pawn not ready yet: try again shortly.
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(RetryBindTimerHandle, this, &ThisClass::TryBindToOwningPlayer, 0.2f, false);
	}
}

void UWAV_AttributeWidget::BindToActor(AActor* Actor)
{
	BindToAbilitySystem(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Actor));
}

void UWAV_AttributeWidget::BindToAbilitySystem(UAbilitySystemComponent* InAbilitySystem)
{
	if (BoundAbilitySystem.Get() == InAbilitySystem) return;

	Unbind();
	BoundAbilitySystem = InAbilitySystem;
	if (!InAbilitySystem) return;

	if (Attribute.IsValid())
	{
		ValueChangedHandle = InAbilitySystem->GetGameplayAttributeValueChangeDelegate(Attribute).AddUObject(this, &ThisClass::OnAttributeValueChanged);
	}
	if (MaxAttribute.IsValid())
	{
		MaxChangedHandle = InAbilitySystem->GetGameplayAttributeValueChangeDelegate(MaxAttribute).AddUObject(this, &ThisClass::OnAttributeValueChanged);
	}
	RefreshFromAbilitySystem();
}

void UWAV_AttributeWidget::Unbind()
{
	if (UAbilitySystemComponent* ASC = BoundAbilitySystem.Get())
	{
		if (Attribute.IsValid())
		{
			ASC->GetGameplayAttributeValueChangeDelegate(Attribute).Remove(ValueChangedHandle);
		}
		if (MaxAttribute.IsValid())
		{
			ASC->GetGameplayAttributeValueChangeDelegate(MaxAttribute).Remove(MaxChangedHandle);
		}
	}
	ValueChangedHandle.Reset();
	MaxChangedHandle.Reset();
	BoundAbilitySystem.Reset();
}

void UWAV_AttributeWidget::OnAttributeValueChanged(const FOnAttributeChangeData& Data)
{
	RefreshFromAbilitySystem();
}

void UWAV_AttributeWidget::RefreshFromAbilitySystem()
{
	const UAbilitySystemComponent* ASC = BoundAbilitySystem.Get();
	if (!ASC) return;

	bool bFound = false;
	CurrentValue = Attribute.IsValid() ? ASC->GetGameplayAttributeValue(Attribute, bFound) : 0.f;
	CurrentMaxValue = MaxAttribute.IsValid() ? ASC->GetGameplayAttributeValue(MaxAttribute, bFound) : -1.f;
	UpdateVisuals();
	BP_OnAttributeChanged(CurrentValue, CurrentMaxValue);
}

void UWAV_AttributeWidget::UpdateVisuals()
{
	const bool bHasMax = MaxAttribute.IsValid();
	if (AttributeBar)
	{
		AttributeBar->SetPercent(bHasMax && CurrentMaxValue > 0.f ? FMath::Clamp(CurrentValue / CurrentMaxValue, 0.f, 1.f) : 0.f);
	}
	if (ValueText)
	{
		FFormatNamedArguments Args;
		Args.Add(TEXT("Value"), FText::AsNumber(FMath::FloorToInt(CurrentValue)));
		Args.Add(TEXT("Max"), FText::AsNumber(FMath::FloorToInt(FMath::Max(CurrentMaxValue, 0.f))));
		ValueText->SetText(FText::Format(ValueFormat, Args));
	}
}
