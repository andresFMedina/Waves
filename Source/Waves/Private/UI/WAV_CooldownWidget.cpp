// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WAV_CooldownWidget.h"

#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Utils/WAV_BlueprintLibrary.h"

void UWAV_CooldownWidget::NativePreConstruct()
{
	Super::NativePreConstruct();

	if (NameText)
	{
		NameText->SetText(AbilityName);
	}
	if (KeyText)
	{
		KeyText->SetText(KeyHint);
	}
	ApplyState(false, 0.f, 0.f);
}

void UWAV_CooldownWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	float TimeRemaining = 0.f;
	float Duration = 0.f;
	const bool bNowOnCooldown = AbilityTag.IsValid()
		&& UWAV_BlueprintLibrary::GetAbilityCooldown(GetOwningPlayerPawn(), AbilityTag, TimeRemaining, Duration);
	ApplyState(bNowOnCooldown, TimeRemaining, Duration);
}

void UWAV_CooldownWidget::ApplyState(bool bNowOnCooldown, float TimeRemaining, float Duration)
{
	if (CooldownBar)
	{
		CooldownBar->SetPercent(bNowOnCooldown && Duration > 0.f ? FMath::Clamp(TimeRemaining / Duration, 0.f, 1.f) : 0.f);
	}
	if (CooldownText)
	{
		if (bNowOnCooldown)
		{
			FNumberFormattingOptions Format;
			Format.MinimumFractionalDigits = TimeRemaining < 1.f ? 1 : 0;
			Format.MaximumFractionalDigits = Format.MinimumFractionalDigits;
			Format.RoundingMode = ERoundingMode::FromZero;
			CooldownText->SetText(FText::AsNumber(TimeRemaining, &Format));
		}
		else
		{
			CooldownText->SetText(FText::GetEmpty());
		}
	}

	if (!bInitialized || bNowOnCooldown != bOnCooldown)
	{
		bInitialized = true;
		bOnCooldown = bNowOnCooldown;
		OnCooldownStateChanged(bOnCooldown);
	}
}
