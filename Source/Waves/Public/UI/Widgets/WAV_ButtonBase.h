// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "WAV_ButtonBase.generated.h"

class UBorder;
class UTextBlock;

/**
 * CommonUI button with a text label and a tinted background, styled in its WBP (no CommonButtonStyle needed).
 * Optional children: LabelText (gets ButtonText) and Background (tinted Normal / Hovered / Pressed).
 */
UCLASS(Abstract, BlueprintType)
class WAVES_API UWAV_ButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Waves|UI")
	void SetButtonText(const FText& InText);

protected:
	virtual void NativePreConstruct() override;
	virtual void NativeOnHovered() override;
	virtual void NativeOnUnhovered() override;
	virtual void NativeOnPressed() override;
	virtual void NativeOnReleased() override;

	void SetBackgroundColor(const FLinearColor& Color) const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FText ButtonText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FLinearColor NormalColor = FLinearColor(0.01f, 0.03f, 0.06f, 0.85f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FLinearColor HoveredColor = FLinearColor(0.04f, 0.25f, 0.5f, 0.95f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	FLinearColor PressedColor = FLinearColor(0.1f, 0.5f, 0.85f, 1.f);

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> LabelText;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|UI", meta = (BindWidgetOptional))
	TObjectPtr<UBorder> Background;
};
