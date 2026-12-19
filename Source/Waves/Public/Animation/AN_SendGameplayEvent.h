// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AN_SendGameplayEvent.generated.h"

/**
 * Sends EventTag to the animated actor (Instigator = Target = that actor) so the active ability can react
 * at an exact frame of the montage (e.g. WavesTags.Events.AreaBurst for UWAV_AreaBurstAbility).
 */
UCLASS(meta = (DisplayName = "Send Gameplay Event"))
class WAVES_API UAN_SendGameplayEvent : public UAnimNotify
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Event")
	FGameplayTag EventTag;

	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	virtual FString GetNotifyName_Implementation() const override;
};
