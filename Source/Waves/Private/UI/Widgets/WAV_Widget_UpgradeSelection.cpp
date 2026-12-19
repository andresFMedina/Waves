// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widgets/WAV_Widget_UpgradeSelection.h"

#include "Components/HorizontalBoxSlot.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBoxSlot.h"
#include "Progression/WAV_ProgressionComponent.h"
#include "UI/Widgets/WAV_UpgradeChoiceButton.h"

UWAV_Widget_UpgradeSelection::UWAV_Widget_UpgradeSelection()
{
	InputMode = EWAV_WidgetInputMode::Menu;
	MouseCaptureMode = EMouseCaptureMode::NoCapture;
	bIsModal = true;
}

void UWAV_Widget_UpgradeSelection::NativeOnActivated()
{
	Super::NativeOnActivated();

	UWAV_ProgressionComponent* Component = UWAV_ProgressionComponent::FindProgressionComponent(GetOwningPlayer());
	Progression = Component;
	if (!Component)
	{
		DeactivateWidget();
		return;
	}

	Component->OnUpgradeChoicesReady.AddUniqueDynamic(this, &ThisClass::HandleChoicesReady);
	Component->OnUpgradeSelectionFinished.AddUniqueDynamic(this, &ThisClass::HandleSelectionFinished);

	if (Component->IsChoosingUpgrade())
	{
		BuildChoices(Component->GetCurrentChoices());
	}
	else
	{
		DeactivateWidget();
	}
}

void UWAV_Widget_UpgradeSelection::NativeOnDeactivated()
{
	if (UWAV_ProgressionComponent* Component = Progression.Get())
	{
		Component->OnUpgradeChoicesReady.RemoveDynamic(this, &ThisClass::HandleChoicesReady);
		Component->OnUpgradeSelectionFinished.RemoveDynamic(this, &ThisClass::HandleSelectionFinished);
	}
	Progression.Reset();
	Super::NativeOnDeactivated();
}

UWidget* UWAV_Widget_UpgradeSelection::NativeGetDesiredFocusTarget() const
{
	return ChoiceButtons.IsEmpty() ? Super::NativeGetDesiredFocusTarget() : ChoiceButtons[0].Get();
}

void UWAV_Widget_UpgradeSelection::HandleChoicesReady(const TArray<FWAV_UpgradeChoice>& Choices)
{
	BuildChoices(Choices);
}

void UWAV_Widget_UpgradeSelection::HandleSelectionFinished()
{
	DeactivateWidget();
}

void UWAV_Widget_UpgradeSelection::BuildChoices(const TArray<FWAV_UpgradeChoice>& Choices)
{
	if (!ChoicesPanel || !ChoiceButtonClass) return;

	ChoicesPanel->ClearChildren();
	ChoiceButtons.Reset();

	for (int32 Index = 0; Index < Choices.Num(); ++Index)
	{
		UWAV_UpgradeChoiceButton* Button = CreateWidget<UWAV_UpgradeChoiceButton>(this, ChoiceButtonClass);
		if (!Button) continue;

		Button->SetChoice(Choices[Index], Index);
		Button->OnClicked().AddUObject(this, &ThisClass::HandleChoiceClicked, static_cast<UCommonButtonBase*>(Button));

		UPanelSlot* PanelSlot = ChoicesPanel->AddChild(Button);
		if (UHorizontalBoxSlot* HSlot = Cast<UHorizontalBoxSlot>(PanelSlot))
		{
			HSlot->SetPadding(ChoicePadding);
			HSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
			HSlot->SetVerticalAlignment(VAlign_Fill);
		}
		else if (UVerticalBoxSlot* VSlot = Cast<UVerticalBoxSlot>(PanelSlot))
		{
			VSlot->SetPadding(ChoicePadding);
			VSlot->SetHorizontalAlignment(HAlign_Fill);
		}
		ChoiceButtons.Add(Button);
	}

	if (const UWAV_ProgressionComponent* Component = Progression.Get())
	{
		if (TitleText)
		{
			FFormatNamedArguments Args;
			// The level being resolved: current level minus the ones still queued after it.
			Args.Add(TEXT("Level"), FText::AsNumber(Component->GetPlayerLevel() - Component->GetPendingLevelUps() + 1));
			TitleText->SetText(FText::Format(TitleFormat, Args));
		}
		if (PendingText)
		{
			const int32 MoreAfterThis = Component->GetPendingLevelUps() - 1;
			FFormatNamedArguments Args;
			Args.Add(TEXT("Pending"), FText::AsNumber(MoreAfterThis));
			PendingText->SetText(FText::Format(PendingFormat, Args));
			PendingText->SetVisibility(MoreAfterThis > 0 ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
		}
	}

	if (!ChoiceButtons.IsEmpty())
	{
		ChoiceButtons[0]->SetFocus();
	}
}

void UWAV_Widget_UpgradeSelection::HandleChoiceClicked(UCommonButtonBase* Button)
{
	const UWAV_UpgradeChoiceButton* ChoiceButton = Cast<UWAV_UpgradeChoiceButton>(Button);
	UWAV_ProgressionComponent* Component = Progression.Get();
	if (!ChoiceButton || !Component) return;

	// May synchronously rebuild this screen (next queued level) or deactivate it (no more level ups).
	Component->ChooseUpgrade(ChoiceButton->GetChoiceIndex());
}
