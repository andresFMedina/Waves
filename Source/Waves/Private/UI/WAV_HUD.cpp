// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WAV_HUD.h"

#include "Blueprint/UserWidget.h"
#include "Character/BaseCharacter.h"
#include "Game/WAV_GameMode.h"
#include "GameFramework/PlayerController.h"
#include "Progression/WAV_ProgressionComponent.h"
#include "Subsystems/FrontendUISubsystem.h"
#include "TimerManager.h"
#include "UI/Widgets/WAV_Widget_ActivatableBase.h"
#include "UI/Widgets/Widget_PrimaryLayout.h"
#include "Utils/FrontendGameplayTags.h"

AWAV_HUD::AWAV_HUD()
{
	HUDWidgetTag = FrontendGameplayTags::FrontendWidgets::Frontend_Widget_PlayerHUD;
	UpgradeWidgetTag = FrontendGameplayTags::FrontendWidgets::Frontend_Widget_UpgradeSelection;
	GameOverWidgetTag = FrontendGameplayTags::FrontendWidgets::Frontend_Widget_GameOver;
}

void AWAV_HUD::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = GetOwningPlayerController();
	if (!PC || !PC->IsLocalController()) return;

	UFrontendUISubsystem* UISubsystem = UFrontendUISubsystem::Get(this);
	if (!UISubsystem || !PrimaryLayoutClass)
	{
		UE_LOG(LogTemp, Error, TEXT("WAV_HUD: missing PrimaryLayoutClass or Frontend UI subsystem"));
		return;
	}

	PrimaryLayout = CreateWidget<UWidget_PrimaryLayout>(PC, PrimaryLayoutClass);
	PrimaryLayout->AddToViewport();
	UISubsystem->RegisterCreatedPrimaryLayoutWidget(PrimaryLayout);
	UISubsystem->PushWidgetByTagAsync(PC, HUDWidgetTag, FrontendGameplayTags::WidgetStack::Frontend_WidgetStack_GameHud);

	if (UWAV_ProgressionComponent* Progression = UWAV_ProgressionComponent::FindProgressionComponent(PC))
	{
		Progression->OnUpgradeChoicesReady.AddUniqueDynamic(this, &ThisClass::HandleUpgradeChoicesReady);
		if (Progression->IsChoosingUpgrade())
		{
			HandleUpgradeChoicesReady(Progression->GetCurrentChoices());
		}
	}

	PC->OnPossessedPawnChanged.AddUniqueDynamic(this, &ThisClass::HandlePossessedPawnChanged);
	HandlePossessedPawnChanged(nullptr, PC->GetPawn());
}

void AWAV_HUD::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(GameOverTimerHandle);
	if (ABaseCharacter* Character = WatchedCharacter.Get())
	{
		Character->OnDeath.RemoveDynamic(this, &ThisClass::HandlePawnDeath);
	}
	if (APlayerController* PC = GetOwningPlayerController())
	{
		PC->OnPossessedPawnChanged.RemoveDynamic(this, &ThisClass::HandlePossessedPawnChanged);
		if (UWAV_ProgressionComponent* Progression = UWAV_ProgressionComponent::FindProgressionComponent(PC))
		{
			Progression->OnUpgradeChoicesReady.RemoveDynamic(this, &ThisClass::HandleUpgradeChoicesReady);
		}
	}
	if (PrimaryLayout)
	{
		PrimaryLayout->RemoveFromParent();
		PrimaryLayout = nullptr;
	}
	Super::EndPlay(EndPlayReason);
}

void AWAV_HUD::HandlePossessedPawnChanged(APawn* OldPawn, APawn* NewPawn)
{
	if (ABaseCharacter* Previous = WatchedCharacter.Get())
	{
		Previous->OnDeath.RemoveDynamic(this, &ThisClass::HandlePawnDeath);
	}
	WatchedCharacter = Cast<ABaseCharacter>(NewPawn);
	if (ABaseCharacter* Character = WatchedCharacter.Get())
	{
		Character->OnDeath.AddUniqueDynamic(this, &ThisClass::HandlePawnDeath);
	}
}

void AWAV_HUD::HandlePawnDeath(ABaseCharacter* DeadCharacter)
{
	if (bGameOverShown) return;

	if (bStopWavesOnPlayerDeath)
	{
		if (AWAV_GameMode* GameMode = GetWorld()->GetAuthGameMode<AWAV_GameMode>())
		{
			GameMode->StopWaves();
		}
	}
	if (GameOverDelay > 0.f)
	{
		GetWorldTimerManager().SetTimer(GameOverTimerHandle, this, &ThisClass::ShowGameOver, GameOverDelay, false);
	}
	else
	{
		ShowGameOver();
	}
}

void AWAV_HUD::ShowGameOver()
{
	if (bGameOverShown) return;
	bGameOverShown = true;

	if (UFrontendUISubsystem* UISubsystem = UFrontendUISubsystem::Get(this))
	{
		UISubsystem->PushWidgetByTagAsync(GetOwningPlayerController(), GameOverWidgetTag,
			FrontendGameplayTags::WidgetStack::Frontend_WidgetStack_GameMenu);
	}
}

void AWAV_HUD::HandleUpgradeChoicesReady(const TArray<FWAV_UpgradeChoice>& Choices)
{
	// The open screen refreshes itself for the next queued level.
	if (bUpgradeScreenOpen || bGameOverShown) return;

	UFrontendUISubsystem* UISubsystem = UFrontendUISubsystem::Get(this);
	if (!UISubsystem) return;

	bUpgradeScreenOpen = true;
	TWeakObjectPtr<AWAV_HUD> WeakThis(this);
	UISubsystem->PushWidgetByTagAsync(GetOwningPlayerController(), UpgradeWidgetTag,
		FrontendGameplayTags::WidgetStack::Frontend_WidgetStack_Modal,
		[WeakThis](UWAV_Widget_ActivatableBase* Widget)
		{
			Widget->OnDeactivated().AddLambda([WeakThis]()
			{
				if (AWAV_HUD* HUD = WeakThis.Get())
				{
					HUD->bUpgradeScreenOpen = false;
				}
			});
			// Already closed itself (selection finished during the async load).
			if (!Widget->IsActivated())
			{
				if (AWAV_HUD* HUD = WeakThis.Get())
				{
					HUD->bUpgradeScreenOpen = false;
				}
			}
		});
}
