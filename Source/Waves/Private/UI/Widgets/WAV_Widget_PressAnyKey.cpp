// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widgets/WAV_Widget_PressAnyKey.h"

#include "Containers/Ticker.h"
#include "Framework/Application/IInputProcessor.h"
#include "Framework/Application/SlateApplication.h"
#include "Subsystems/FrontendUISubsystem.h"
#include "Utils/FrontendGameplayTags.h"

/** Slate pre-processor that reports the first key / button press without consuming it. */
class FWAV_AnyKeyInputProcessor : public IInputProcessor
{
public:
	explicit FWAV_AnyKeyInputProcessor(TFunction<void()> InOnAnyKey) : OnAnyKey(MoveTemp(InOnAnyKey)) {}

	virtual void Tick(const float DeltaTime, FSlateApplication& SlateApp, TSharedRef<ICursor> Cursor) override {}

	virtual bool HandleKeyDownEvent(FSlateApplication& SlateApp, const FKeyEvent& InKeyEvent) override
	{
		if (!InKeyEvent.IsRepeat())
		{
			Fire();
		}
		return false;
	}

	virtual bool HandleMouseButtonDownEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent) override
	{
		Fire();
		return false;
	}

	virtual const TCHAR* GetDebugName() const override { return TEXT("WAV_AnyKeyInputProcessor"); }

private:
	void Fire()
	{
		if (!bFired && OnAnyKey)
		{
			bFired = true;
			OnAnyKey();
		}
	}

	TFunction<void()> OnAnyKey;
	bool bFired = false;
};

UWAV_Widget_PressAnyKey::UWAV_Widget_PressAnyKey()
{
	InputMode = EWAV_WidgetInputMode::Menu;
	MouseCaptureMode = EMouseCaptureMode::NoCapture;
	NextWidgetTag = FrontendGameplayTags::FrontendWidgets::Frontend_Widget_MainMenu;
	NextStackTag = FrontendGameplayTags::WidgetStack::Frontend_WidgetStack_Frontend;
}

void UWAV_Widget_PressAnyKey::NativeOnActivated()
{
	Super::NativeOnActivated();
	bContinuing = false;
	StartListening();
}

void UWAV_Widget_PressAnyKey::NativeOnDeactivated()
{
	StopListening();
	Super::NativeOnDeactivated();
}

void UWAV_Widget_PressAnyKey::NativeDestruct()
{
	StopListening();
	Super::NativeDestruct();
}

void UWAV_Widget_PressAnyKey::StartListening()
{
	if (InputProcessor || !FSlateApplication::IsInitialized()) return;

	TWeakObjectPtr<UWAV_Widget_PressAnyKey> WeakThis(this);
	InputProcessor = MakeShared<FWAV_AnyKeyInputProcessor>([WeakThis]()
	{
		if (UWAV_Widget_PressAnyKey* StrongThis = WeakThis.Get())
		{
			StrongThis->HandleAnyKey();
		}
	});
	FSlateApplication::Get().RegisterInputPreProcessor(InputProcessor);
}

void UWAV_Widget_PressAnyKey::StopListening()
{
	if (InputProcessor && FSlateApplication::IsInitialized())
	{
		FSlateApplication::Get().UnregisterInputPreProcessor(InputProcessor);
	}
	InputProcessor.Reset();
}

void UWAV_Widget_PressAnyKey::HandleAnyKey()
{
	if (bContinuing) return;
	bContinuing = true;

	// Don't change the widget tree from inside Slate's input processing: continue on the next tick.
	TWeakObjectPtr<UWAV_Widget_PressAnyKey> WeakThis(this);
	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([WeakThis](float)
	{
		if (UWAV_Widget_PressAnyKey* StrongThis = WeakThis.Get())
		{
			StrongThis->Continue();
		}
		return false;
	}));
}

void UWAV_Widget_PressAnyKey::Continue()
{
	StopListening();
	if (NextWidgetTag.IsValid() && NextStackTag.IsValid())
	{
		if (UFrontendUISubsystem* UISubsystem = UFrontendUISubsystem::Get(this))
		{
			UISubsystem->PushWidgetByTagAsync(GetOwningPlayer(), NextWidgetTag, NextStackTag);
		}
	}
	DeactivateWidget();
}
