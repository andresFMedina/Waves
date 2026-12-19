// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/Enemy/WAV_SearchForTarget.h"

#include "AbilitySystemComponent.h"
#include "Abilities/Async/AbilityAsync_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "AbilitySystem/AbilityTasks/WAV_WaitGameplayEvent.h"
#include "Character/WAV_Enemy.h"
#include "Runtime/AIModule/Classes/AIController.h"
#include "Runtime/AIModule/Classes/Tasks/AITask_MoveTo.h"
#include "Utils/GameplayTags.h"
#include "Utils/WAV_BlueprintLibrary.h"

UWAV_SearchForTarget::UWAV_SearchForTarget()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;	
}

void UWAV_SearchForTarget::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	OwningEnemy = Cast<AWAV_Enemy>(GetAvatarActorFromActorInfo());
	check(OwningEnemy.IsValid());
	OwningAIController = Cast<AAIController>(OwningEnemy->GetController());
	check(OwningAIController.IsValid());

	StartSearch();

	WaitGameplayEventTask = UWAV_WaitGameplayEvent::WaitGameplayEventToActorProxy(GetAvatarActorFromActorInfo(), WavesTags::Events::Enemy::EndAttack);
	WaitGameplayEventTask->EventReceived.AddDynamic(this, &ThisClass::EndAttackEventReceived);
	WaitGameplayEventTask->StartActivation();
}

void UWAV_SearchForTarget::StartSearch()
{
	if (!OwningEnemy.IsValid()) return;
	const float SearchDelay = FMath::RandRange(OwningEnemy->MinAttackDelay, OwningEnemy->MaxAttackDelay);
	SearchDelayTask = UAbilityTask_WaitDelay::WaitDelay(this, SearchDelay);
	SearchDelayTask->OnFinish.AddDynamic(this, &ThisClass::Search);
	SearchDelayTask->Activate();
}

void UWAV_SearchForTarget::EndAttackEventReceived(FGameplayEventData Payload)
{
	StartSearch();
}

void UWAV_SearchForTarget::Search()
{
	const FVector SearchOrigin = GetAvatarActorFromActorInfo()->GetActorLocation();
	FClosestActorWithTagResult ClosestActorResult = UWAV_BlueprintLibrary::FindClosestActorWithTag(this, SearchOrigin, WAVTags::Player);

	TargetCharacter = Cast<ABaseCharacter>(ClosestActorResult.Actor);
	if (!TargetCharacter.IsValid())
	{
		StartSearch();
		return;
	}
	if (TargetCharacter->IsAlive())
	{
		MoveToTargetAndAttack();
		return;
	}

	StartSearch();
}

void UWAV_SearchForTarget::MoveToTargetAndAttack()
{
	if (!OwningEnemy.IsValid() || !OwningAIController.IsValid() || !TargetCharacter.IsValid())return;
	if (OwningEnemy->IsAlive())
	{
		MoveToLocationOrActorTask = UAITask_MoveTo::AIMoveTo(
			OwningAIController.Get(),
			FVector(),
			TargetCharacter.Get(),
			OwningEnemy->AcceptanceRadius);

		MoveToLocationOrActorTask->OnMoveTaskFinished.AddUObject(this, &ThisClass::AttackTarget);
		MoveToLocationOrActorTask->ConditionalPerformMove();
	}
	
}

void UWAV_SearchForTarget::AttackTarget(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* AIController)
{
	if (!OwningEnemy.IsValid() || !TargetCharacter.IsValid()) return;
	OwningEnemy->RotateToTarget(TargetCharacter.Get());
	
	AttackDelayTask = UAbilityTask_WaitDelay::WaitDelay(this, OwningEnemy->GetRotateToTargetDuration());
	AttackDelayTask->OnFinish.AddDynamic(this, &ThisClass::Attack);
	AttackDelayTask->Activate();
}

void UWAV_SearchForTarget::Attack()
{
	const FGameplayTag AttackTag = WavesTags::WavesAbilities::Enemy::Attack;
	GetAbilitySystemComponentFromActorInfo()->TryActivateAbilitiesByTag(AttackTag.GetSingleTagContainer());
}
