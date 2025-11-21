// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AbilityTasks/WAV_WaitGameplayEvent.h"

void UWAV_WaitGameplayEvent::StartActivation()
{
	Activate();
}

UWAV_WaitGameplayEvent* UWAV_WaitGameplayEvent::WaitGameplayEventToActorProxy(AActor* TargetActor,
	FGameplayTag EventTag, bool OnlyTriggerOnce, bool OnlyMatchExact)
{
	UWAV_WaitGameplayEvent* WaitGameplayEvent = NewObject<UWAV_WaitGameplayEvent>();
	WaitGameplayEvent->SetAbilityActor(TargetActor);
	WaitGameplayEvent->Tag = EventTag;
	WaitGameplayEvent->OnlyTriggerOnce = OnlyTriggerOnce;
	WaitGameplayEvent->OnlyMatchExact = OnlyMatchExact;
	return WaitGameplayEvent;
}
