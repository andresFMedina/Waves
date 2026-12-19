// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystems/FrontendUISubsystem.h"
#include "Engine/AssetManager.h"
#include "UI/Widgets/WAV_Widget_ActivatableBase.h"
#include "UI/Widgets/Widget_PrimaryLayout.h"
#include "Widgets/CommonActivatableWidgetContainer.h"

#include "DeveloperSettings/FrontendDeveloperSettings.h"

UFrontendUISubsystem* UFrontendUISubsystem::Get(const UObject* WorldContextObject)
{
	if (GEngine)
	{
		UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);

		return UGameInstance::GetSubsystem<UFrontendUISubsystem>(World->GetGameInstance());
	}

	return nullptr;
}

bool UFrontendUISubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	if(!CastChecked<UGameInstance>(Outer)->IsDedicatedServerInstance())
	{
		TArray<UClass*> FoundClasses;
		GetDerivedClasses(GetClass(), FoundClasses);
		return FoundClasses.IsEmpty();
	}

	return false;
}

void UFrontendUISubsystem::RegisterCreatedPrimaryLayoutWidget(UWidget_PrimaryLayout* InCreatedWidget)
{
	check(InCreatedWidget);
	CreatedPrimaryLayout = InCreatedWidget;
	UE_LOG(LogTemp, Verbose, TEXT("Frontend: primary layout %s registered"), *GetNameSafe(InCreatedWidget));
}

void UFrontendUISubsystem::PushWidgetByTagAsync(APlayerController* OwningPlayer, const FGameplayTag& InWidgetTag,
	const FGameplayTag& InStackTag, TFunction<void(UWAV_Widget_ActivatableBase*)> OnPushed)
{
	const UFrontendDeveloperSettings* Settings = GetDefault<UFrontendDeveloperSettings>();
	const TSoftClassPtr<UWAV_Widget_ActivatableBase>* SoftClass = Settings->FrontendWidgetMap.Find(InWidgetTag);
	if (!SoftClass || SoftClass->IsNull())
	{
		UE_LOG(LogTemp, Error, TEXT("Frontend: no widget mapped to %s in Frontend Settings"), *InWidgetTag.ToString());
		return;
	}
	if (!CreatedPrimaryLayout || !CreatedPrimaryLayout->HasWidgetStack(InStackTag))
	{
		UE_LOG(LogTemp, Error, TEXT("Frontend: cannot push %s, stack %s is not registered"), *InWidgetTag.ToString(), *InStackTag.ToString());
		return;
	}

	TWeakObjectPtr<APlayerController> WeakPlayer(OwningPlayer);
	PushSoftWidgetToStackAsync(InStackTag, *SoftClass,
		[WeakPlayer, OnPushed](EAsyncPushWidgetState State, UWAV_Widget_ActivatableBase* Widget)
		{
			if (!Widget) return;
			if (State == EAsyncPushWidgetState::OnCreatedBeforePush)
			{
				if (APlayerController* PC = WeakPlayer.Get())
				{
					Widget->SetOwningPlayer(PC);
				}
				return;
			}
			if (UWidget* FocusTarget = Widget->GetDesiredFocusTarget())
			{
				FocusTarget->SetFocus();
			}
			if (OnPushed)
			{
				OnPushed(Widget);
			}
		});
}

void UFrontendUISubsystem::PushSoftWidgetToStackAsync(const FGameplayTag& InWidgetStackTag,
	TSoftClassPtr<UWAV_Widget_ActivatableBase> InSoftWidgetClass,
	TFunction<void(EAsyncPushWidgetState, UWAV_Widget_ActivatableBase*)> AsyncPushStateCallback)
{
	check(!InSoftWidgetClass.IsNull());
	UAssetManager::Get().GetStreamableManager().RequestAsyncLoad(
		InSoftWidgetClass.ToSoftObjectPath(),
		FStreamableDelegate::CreateLambda([InSoftWidgetClass,InWidgetStackTag, AsyncPushStateCallback, this]()
		{
			UClass* LoadedWidgetClass = InSoftWidgetClass.Get();

			check(LoadedWidgetClass && CreatedPrimaryLayout);
			UCommonActivatableWidgetContainerBase* FoundWidgetStack = CreatedPrimaryLayout->FindWidgetStackByTag(InWidgetStackTag);
			UWAV_Widget_ActivatableBase* CreatedWidget = FoundWidgetStack->AddWidget<UWAV_Widget_ActivatableBase>
			(
				LoadedWidgetClass,
				[AsyncPushStateCallback](UWAV_Widget_ActivatableBase& CreatedWidgetInstance)
				{
					AsyncPushStateCallback(EAsyncPushWidgetState::OnCreatedBeforePush, &CreatedWidgetInstance);
				}
			);
			AsyncPushStateCallback(EAsyncPushWidgetState::AfterPush, CreatedWidget);
		})
		);
}
