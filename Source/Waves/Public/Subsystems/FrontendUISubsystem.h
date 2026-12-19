// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "FrontendUISubsystem.generated.h"

class UWAV_Widget_ActivatableBase;
struct FGameplayTag;
class UWidget_PrimaryLayout;

enum class EAsyncPushWidgetState: uint8
{
	OnCreatedBeforePush,
	AfterPush
};
/**
 * 
 */
UCLASS()
class WAVES_API UFrontendUISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	static UFrontendUISubsystem* Get(const UObject* WorldContextObject);

	// Begin USubsystem Interface
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	// End USubsystem Interface

	UFUNCTION(BlueprintCallable, Category = "Frontend")
	void RegisterCreatedPrimaryLayoutWidget(UWidget_PrimaryLayout* InCreatedWidget);

	void PushSoftWidgetToStackAsync(const FGameplayTag& InWidgetStackTag, TSoftClassPtr<UWAV_Widget_ActivatableBase> InSoftWidgetClass, TFunction<void(EAsyncPushWidgetState, UWAV_Widget_ActivatableBase*)> AsyncPushStateCallback);

	/**
	 * Loads the widget mapped to InWidgetTag (Frontend Settings), pushes it onto InStackTag owned by OwningPlayer and
	 * focuses its desired focus target. OnPushed runs after the push. Logs an error if the tag or the stack is unknown.
	 */
	void PushWidgetByTagAsync(APlayerController* OwningPlayer, const FGameplayTag& InWidgetTag, const FGameplayTag& InStackTag,
		TFunction<void(UWAV_Widget_ActivatableBase*)> OnPushed = nullptr);

	bool HasPrimaryLayout() const { return CreatedPrimaryLayout != nullptr; }

private:
	UPROPERTY(Transient)
	TObjectPtr<UWidget_PrimaryLayout> CreatedPrimaryLayout;
};
