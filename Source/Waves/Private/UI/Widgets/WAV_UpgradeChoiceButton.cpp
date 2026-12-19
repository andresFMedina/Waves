// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widgets/WAV_UpgradeChoiceButton.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"

void UWAV_UpgradeChoiceButton::SetChoice(const FWAV_UpgradeChoice& InChoice, int32 InChoiceIndex)
{
	ChoiceIndex = InChoiceIndex;
	const FWAV_UpgradeDefinition& Definition = InChoice.Definition;

	SetButtonText(Definition.DisplayName);
	if (NameText)
	{
		NameText->SetText(Definition.DisplayName);
	}
	if (DescriptionText)
	{
		DescriptionText->SetText(Definition.Description);
	}
	if (PicksText)
	{
		FFormatNamedArguments Args;
		Args.Add(TEXT("Picks"), FText::AsNumber(InChoice.TimesPicked));
		PicksText->SetText(FText::Format(PicksFormat, Args));
		PicksText->SetVisibility(InChoice.TimesPicked > 0 ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
	if (IconImage)
	{
		// Icons are small and few: a synchronous load while the game is paused is fine.
		UTexture2D* Icon = Definition.Icon.IsNull() ? nullptr : Definition.Icon.LoadSynchronous();
		if (Icon)
		{
			IconImage->SetBrushFromTexture(Icon);
		}
		IconImage->SetVisibility(Icon ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}
	OnChoiceSet(InChoice);
}
