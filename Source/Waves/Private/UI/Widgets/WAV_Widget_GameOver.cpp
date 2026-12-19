// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widgets/WAV_Widget_GameOver.h"

#include "Components/TextBlock.h"
#include "Game/WAV_GameMode.h"
#include "Kismet/GameplayStatics.h"
#include "UI/Widgets/WAV_ButtonBase.h"

UWAV_Widget_GameOver::UWAV_Widget_GameOver()
{
	InputMode = EWAV_WidgetInputMode::Menu;
	MouseCaptureMode = EMouseCaptureMode::NoCapture;
}

void UWAV_Widget_GameOver::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (RetryButton)
	{
		RetryButton->OnClicked().AddUObject(this, &ThisClass::HandleRetryClicked);
	}
	if (MenuButton)
	{
		MenuButton->OnClicked().AddUObject(this, &ThisClass::HandleMenuClicked);
	}
}

void UWAV_Widget_GameOver::NativeOnActivated()
{
	Super::NativeOnActivated();

	if (WaveText)
	{
		const AWAV_GameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<AWAV_GameMode>() : nullptr;
		FFormatNamedArguments Args;
		Args.Add(TEXT("Wave"), FText::AsNumber(GameMode ? FMath::Max(GameMode->GetCurrentWave(), 1) : 1));
		WaveText->SetText(FText::Format(WaveFormat, Args));
	}
}

UWidget* UWAV_Widget_GameOver::NativeGetDesiredFocusTarget() const
{
	return RetryButton ? RetryButton.Get() : Super::NativeGetDesiredFocusTarget();
}

void UWAV_Widget_GameOver::HandleRetryClicked()
{
	if (!RetryLevel.IsNull())
	{
		UGameplayStatics::OpenLevelBySoftObjectPtr(this, RetryLevel);
	}
	else
	{
		UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this, true)));
	}
}

void UWAV_Widget_GameOver::HandleMenuClicked()
{
	if (!MenuLevel.IsNull())
	{
		UGameplayStatics::OpenLevelBySoftObjectPtr(this, MenuLevel);
	}
}
