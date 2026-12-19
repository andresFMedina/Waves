// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widgets/WAV_Widget_PlayerHUD.h"

#include "Components/TextBlock.h"
#include "Game/WAV_GameMode.h"
#include "TimerManager.h"

UWAV_Widget_PlayerHUD::UWAV_Widget_PlayerHUD()
{
	InputMode = EWAV_WidgetInputMode::Game;
	MouseCaptureMode = EMouseCaptureMode::CapturePermanently_IncludingInitialMouseDown;
}

void UWAV_Widget_PlayerHUD::NativeConstruct()
{
	Super::NativeConstruct();

	if (UWorld* World = GetWorld())
	{
		if (AWAV_GameMode* GM = World->GetAuthGameMode<AWAV_GameMode>())
		{
			GameMode = GM;
			GM->OnWaveStarted.AddUniqueDynamic(this, &ThisClass::HandleWaveStarted);
			GM->OnWaveCleared.AddUniqueDynamic(this, &ThisClass::HandleWaveCleared);
			GM->OnEnemiesRemainingChanged.AddUniqueDynamic(this, &ThisClass::HandleEnemiesRemainingChanged);
		}
		// A world timer: the countdown freezes with the game (pause), like the intermission itself.
		World->GetTimerManager().SetTimer(CountdownTimerHandle, this, &ThisClass::RefreshCountdown, 0.1f, true);
	}
	RefreshAll();
}

void UWAV_Widget_PlayerHUD::NativeDestruct()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(CountdownTimerHandle);
	}
	if (AWAV_GameMode* GM = GameMode.Get())
	{
		GM->OnWaveStarted.RemoveDynamic(this, &ThisClass::HandleWaveStarted);
		GM->OnWaveCleared.RemoveDynamic(this, &ThisClass::HandleWaveCleared);
		GM->OnEnemiesRemainingChanged.RemoveDynamic(this, &ThisClass::HandleEnemiesRemainingChanged);
	}
	GameMode.Reset();
	Super::NativeDestruct();
}

void UWAV_Widget_PlayerHUD::HandleWaveStarted(int32 WaveNumber, int32 EnemyCount)
{
	RefreshAll();
}

void UWAV_Widget_PlayerHUD::HandleWaveCleared(int32 WaveNumber)
{
	RefreshAll();
}

void UWAV_Widget_PlayerHUD::HandleEnemiesRemainingChanged(int32 EnemiesRemaining)
{
	RefreshAll();
}

void UWAV_Widget_PlayerHUD::RefreshAll()
{
	const AWAV_GameMode* GM = GameMode.Get();
	const int32 Wave = GM ? GM->GetCurrentWave() : 0;

	if (WaveText)
	{
		if (Wave > 0)
		{
			FFormatNamedArguments Args;
			Args.Add(TEXT("Wave"), FText::AsNumber(Wave));
			WaveText->SetText(FText::Format(WaveFormat, Args));
		}
		else
		{
			WaveText->SetText(BeforeFirstWaveText);
		}
	}
	if (EnemiesText)
	{
		const bool bInProgress = GM && GM->GetWavePhase() == EWAV_WavePhase::InProgress;
		FFormatNamedArguments Args;
		Args.Add(TEXT("Remaining"), FText::AsNumber(GM ? GM->GetEnemiesRemaining() : 0));
		EnemiesText->SetText(FText::Format(EnemiesFormat, Args));
		EnemiesText->SetVisibility(bInProgress ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
	RefreshCountdown();
}

void UWAV_Widget_PlayerHUD::RefreshCountdown()
{
	if (!CountdownText) return;

	const AWAV_GameMode* GM = GameMode.Get();
	const bool bIntermission = GM && GM->GetWavePhase() == EWAV_WavePhase::Intermission;
	if (bIntermission)
	{
		FFormatNamedArguments Args;
		Args.Add(TEXT("Seconds"), FText::AsNumber(FMath::CeilToInt(GM->GetTimeUntilNextWave())));
		CountdownText->SetText(FText::Format(CountdownFormat, Args));
	}
	CountdownText->SetVisibility(bIntermission ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
}
