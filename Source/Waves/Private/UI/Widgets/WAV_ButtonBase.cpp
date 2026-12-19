// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widgets/WAV_ButtonBase.h"

#include "Components/Border.h"
#include "Components/TextBlock.h"

void UWAV_ButtonBase::SetButtonText(const FText& InText)
{
	ButtonText = InText;
	if (LabelText)
	{
		LabelText->SetText(ButtonText);
	}
}

void UWAV_ButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();

	if (LabelText && !ButtonText.IsEmpty())
	{
		LabelText->SetText(ButtonText);
	}
	SetBackgroundColor(NormalColor);
}

void UWAV_ButtonBase::NativeOnHovered()
{
	Super::NativeOnHovered();
	SetBackgroundColor(HoveredColor);
}

void UWAV_ButtonBase::NativeOnUnhovered()
{
	Super::NativeOnUnhovered();
	SetBackgroundColor(NormalColor);
}

void UWAV_ButtonBase::NativeOnPressed()
{
	Super::NativeOnPressed();
	SetBackgroundColor(PressedColor);
}

void UWAV_ButtonBase::NativeOnReleased()
{
	Super::NativeOnReleased();
	SetBackgroundColor(IsHovered() ? HoveredColor : NormalColor);
}

void UWAV_ButtonBase::SetBackgroundColor(const FLinearColor& Color) const
{
	if (Background)
	{
		Background->SetBrushColor(Color);
	}
}
