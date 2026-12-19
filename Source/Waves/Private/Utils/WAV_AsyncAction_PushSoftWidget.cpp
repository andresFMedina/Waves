// Fill out your copyright notice in the Description page of Project Settings.


#include "Utils/WAV_AsyncAction_PushSoftWidget.h"
#include "Subsystems/FrontendUISubsystem.h"
#include "UI/Widgets/WAV_Widget_ActivatableBase.h"

UWAV_AsyncAction_PushSoftWidget* UWAV_AsyncAction_PushSoftWidget::PushSoftWidget(const UObject* WorldContextObject,
                                                                                 APlayerController* OwningPlayerController,
                                                                                 TSoftClassPtr<UWAV_Widget_ActivatableBase> InSoftWidgetClass,
                                                                                 UPARAM(meta = (Categories = "Frontend.WidgetStack")) FGameplayTag InWidgetStackTag,
                                                                                 bool bFocunsOnNewlyPushedWidget)
{
	checkf(!InSoftWidgetClass.IsNull(), TEXT("PushSoftWidgetoStack was passed as null"));

	if (GEngine)
	{
		if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
		{
			auto Node = NewObject<UWAV_AsyncAction_PushSoftWidget>();
			Node->CacheOwningWorld = World;
			Node->CachedOwningPC = OwningPlayerController;
			Node->CachedSoftWidgetClass = InSoftWidgetClass;
			Node->CachedWidgetStackTag = InWidgetStackTag;
			Node->bCachedFocusOnNewlyPushedWidget = bFocunsOnNewlyPushedWidget;
			
			Node->RegisterWithGameInstance(World);
			
			return Node;
		}
	}
	return nullptr;
}

void UWAV_AsyncAction_PushSoftWidget::Activate()
{
	UFrontendUISubsystem* FrontendUISubsystem = UFrontendUISubsystem::Get(CacheOwningWorld.Get());
	FrontendUISubsystem->PushSoftWidgetToStackAsync(CachedWidgetStackTag, CachedSoftWidgetClass,
		[this](EAsyncPushWidgetState InPushState, UWAV_Widget_ActivatableBase* PushedWidget)
		{
			switch (InPushState) {
			case EAsyncPushWidgetState::OnCreatedBeforePush:
				PushedWidget->SetOwningPlayer(CachedOwningPC.Get());

				OnWidgetCreatedBeforePush.Broadcast(PushedWidget);
				break;
			case EAsyncPushWidgetState::AfterPush:
				AfterPush.Broadcast(PushedWidget);
				if (bCachedFocusOnNewlyPushedWidget)
				{
					if (UWidget* WidgetToFocus = PushedWidget->GetDesiredFocusTarget())
					{
						WidgetToFocus->SetFocus();
					}
				}

				SetReadyToDestroy();
				break;
			}
		
		}
		);
}
