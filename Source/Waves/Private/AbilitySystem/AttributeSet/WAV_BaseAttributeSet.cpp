// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AttributeSet/WAV_BaseAttributeSet.h"
#include "GameplayEffectExtension.h"


void UWAV_BaseAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	if (Data.EvaluatedData.Attribute == GetHealthAttribute() && GetHealth() <= 0.f)
	{
		FGameplayEventData Payload;
		Payload.Instigator = Data.Target.GetAvatarActor();
		//TODO: Create logic to send events for death 
	}

	if (!bAttributesInitialized)
	{
		bAttributesInitialized = true;
		OnAttribInitialized.Broadcast();
	}
}
