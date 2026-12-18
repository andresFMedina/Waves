// Fill out your copyright notice in the Description page of Project Settings.


#include "Progression/WAV_ProgressionComponent.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystem/AttributeSet/WAV_PlayerAttributeSet.h"
#include "Engine/Engine.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerState.h"
#include "GameplayEffect.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogWavesProgression, Log, All);

namespace
{
	/** On-screen debug message keys used by PrintChoices (one per line). */
	constexpr int32 ChoicesMessageKeyBase = 0x57415600;
	constexpr int32 MaxPrintedLines = 8;
}

UWAV_ProgressionComponent::UWAV_ProgressionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

UWAV_ProgressionComponent* UWAV_ProgressionComponent::FindProgressionComponent(const AActor* Actor)
{
	if (!Actor) return nullptr;

	if (UWAV_ProgressionComponent* Found = Actor->FindComponentByClass<UWAV_ProgressionComponent>())
	{
		return Found;
	}

	const APlayerState* PlayerState = nullptr;
	if (const APawn* Pawn = Cast<APawn>(Actor))
	{
		PlayerState = Pawn->GetPlayerState();
	}
	else if (const AController* Controller = Cast<AController>(Actor))
	{
		PlayerState = Controller->PlayerState;
	}

	return PlayerState ? PlayerState->FindComponentByClass<UWAV_ProgressionComponent>() : nullptr;
}

UAbilitySystemComponent* UWAV_ProgressionComponent::GetAbilitySystemComponent() const
{
	const IAbilitySystemInterface* AbilityInterface = Cast<IAbilitySystemInterface>(GetOwner());
	return AbilityInterface ? AbilityInterface->GetAbilitySystemComponent() : nullptr;
}

int32 UWAV_ProgressionComponent::GetPlayerLevel() const
{
	const UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	const FGameplayAttribute LevelAttribute = UWAV_PlayerAttributeSet::GetLevelAttribute();
	return ASC && ASC->HasAttributeSetForAttribute(LevelAttribute) ? FMath::RoundToInt(ASC->GetNumericAttribute(LevelAttribute)) : 1;
}

void UWAV_ProgressionComponent::BeginPlay()
{
	Super::BeginPlay();

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		LevelChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UWAV_PlayerAttributeSet::GetLevelAttribute())
			.AddUObject(this, &ThisClass::OnLevelChanged);
	}
	else
	{
		UE_LOG(LogWavesProgression, Error, TEXT("%s: owner %s has no ability system, level ups will be ignored."), *GetName(), *GetNameSafe(GetOwner()));
	}

	if (!UpgradeData)
	{
		UE_LOG(LogWavesProgression, Warning, TEXT("%s: UpgradeData is not set, level ups will not offer upgrades."), *GetName());
	}
}

void UWAV_ProgressionComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->GetGameplayAttributeValueChangeDelegate(UWAV_PlayerAttributeSet::GetLevelAttribute()).Remove(LevelChangedHandle);
	}
	ClearPrintedChoices();

	Super::EndPlay(EndPlayReason);
}

void UWAV_ProgressionComponent::OnLevelChanged(const FOnAttributeChangeData& Data)
{
	const int32 OldLevel = FMath::RoundToInt(Data.OldValue);
	const int32 NewLevel = FMath::RoundToInt(Data.NewValue);
	if (NewLevel <= OldLevel) return;

	for (int32 Level = OldLevel + 1; Level <= NewLevel; ++Level)
	{
		++PendingLevelUps;
		UE_LOG(LogWavesProgression, Log, TEXT("Level up: %d (pending upgrades: %d)."), Level, PendingLevelUps);
		OnLevelUp.Broadcast(Level, PendingLevelUps);
	}

	// Next tick: the level comes from an effect being executed (an enemy's death), let that frame finish first
	// so that other enemies dying in the same frame still grant their experience before the pause.
	if (!bChoosingUpgrade)
	{
		if (const UWorld* World = GetWorld())
		{
			World->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &ThisClass::OfferNextLevelUp));
		}
	}
}

void UWAV_ProgressionComponent::OfferNextLevelUp()
{
	if (bChoosingUpgrade || PendingLevelUps <= 0) return;

	CurrentChoices = RollChoices();
	if (CurrentChoices.IsEmpty())
	{
		UE_LOG(LogWavesProgression, Warning, TEXT("No upgrade available, %d level up(s) skipped."), PendingLevelUps);
		PendingLevelUps = 0;
		SetPaused(false);
		OnUpgradeSelectionFinished.Broadcast();
		return;
	}

	bChoosingUpgrade = true;
	SetPaused(true);

	UE_LOG(LogWavesProgression, Log, TEXT("Choose an upgrade (%d option(s), %d pending)."), CurrentChoices.Num(), PendingLevelUps);
	PrintChoices();
	OnUpgradeChoicesReady.Broadcast(CurrentChoices);
}

TArray<FWAV_UpgradeChoice> UWAV_ProgressionComponent::RollChoices() const
{
	TArray<FWAV_UpgradeChoice> Candidates;
	if (!UpgradeData) return Candidates;

	for (int32 Index = 0; Index < UpgradeData->Upgrades.Num(); ++Index)
	{
		const FWAV_UpgradeDefinition& Definition = UpgradeData->Upgrades[Index];
		const int32 TimesPicked = PickCounts.FindRef(Index);
		if (!Definition.bEnabled || !Definition.Effect) continue;
		if (Definition.MaxPicks > 0 && TimesPicked >= Definition.MaxPicks) continue;

		FWAV_UpgradeChoice& Choice = Candidates.AddDefaulted_GetRef();
		Choice.UpgradeIndex = Index;
		Choice.Definition = Definition;
		Choice.TimesPicked = TimesPicked;
	}

	// Partial Fisher-Yates: the first ChoicesPerLevel entries end up random and distinct.
	const int32 NumChoices = FMath::Min(UpgradeData->ChoicesPerLevel, Candidates.Num());
	for (int32 Index = 0; Index < NumChoices; ++Index)
	{
		Candidates.Swap(Index, FMath::RandRange(Index, Candidates.Num() - 1));
	}
	Candidates.SetNum(NumChoices);
	return Candidates;
}

bool UWAV_ProgressionComponent::ChooseUpgrade(int32 ChoiceIndex)
{
	if (!bChoosingUpgrade || !CurrentChoices.IsValidIndex(ChoiceIndex))
	{
		UE_LOG(LogWavesProgression, Warning, TEXT("ChooseUpgrade(%d) ignored: %s."), ChoiceIndex,
			bChoosingUpgrade ? TEXT("invalid index") : TEXT("no upgrade is being chosen"));
		return false;
	}

	const FWAV_UpgradeChoice Choice = CurrentChoices[ChoiceIndex];

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		const FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
		const FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(Choice.Definition.Effect, 1.f, Context);
		if (Spec.IsValid())
		{
			ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
		}
	}

	++PickCounts.FindOrAdd(Choice.UpgradeIndex);
	--PendingLevelUps;
	CurrentChoices.Reset();
	bChoosingUpgrade = false;
	ClearPrintedChoices();

	UE_LOG(LogWavesProgression, Log, TEXT("Upgrade chosen: %s (picked %d time(s))."), *Choice.Definition.DisplayName.ToString(), PickCounts.FindRef(Choice.UpgradeIndex));
	OnUpgradeChosen.Broadcast(Choice);

	if (PendingLevelUps > 0)
	{
		// Still paused: offer the next queued level right away.
		OfferNextLevelUp();
	}
	else
	{
		SetPaused(false);
		OnUpgradeSelectionFinished.Broadcast();
	}
	return true;
}

void UWAV_ProgressionComponent::SetPaused(bool bPaused)
{
	if (!bPauseWhileChoosing || bPaused == bPausedByUs) return;

	// Don't take over a pause someone else made (e.g. a pause menu): we would resume the game when done.
	if (bPaused && UGameplayStatics::IsGamePaused(this)) return;

	UGameplayStatics::SetGamePaused(this, bPaused);
	bPausedByUs = bPaused;
}

void UWAV_ProgressionComponent::PrintChoices() const
{
#if !UE_BUILD_SHIPPING
	if (!bPrintChoicesOnScreen || !GEngine) return;

	TArray<FString> Lines;
	Lines.Add(FString::Printf(TEXT("LEVEL UP (%d) - choose with console: WavesChooseUpgrade <index>"), GetPlayerLevel()));
	for (int32 Index = 0; Index < CurrentChoices.Num() && Lines.Num() < MaxPrintedLines; ++Index)
	{
		const FWAV_UpgradeDefinition& Definition = CurrentChoices[Index].Definition;
		Lines.Add(FString::Printf(TEXT("  [%d] %s - %s"), Index, *Definition.DisplayName.ToString(), *Definition.Description.ToString()));
	}

	for (int32 Index = 0; Index < Lines.Num(); ++Index)
	{
		GEngine->AddOnScreenDebugMessage(ChoicesMessageKeyBase + Index, 3600.f, FColor::Cyan, Lines[Index]);
	}
#endif
}

void UWAV_ProgressionComponent::ClearPrintedChoices() const
{
#if !UE_BUILD_SHIPPING
	if (!GEngine) return;
	for (int32 Index = 0; Index < MaxPrintedLines; ++Index)
	{
		GEngine->RemoveOnScreenDebugMessage(ChoicesMessageKeyBase + Index);
	}
#endif
}
