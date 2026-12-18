// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WAV_Enemy.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/WAV_AbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/WAV_BaseAttributeSet.h"
#include "AIController.h"


// Sets default values
AWAV_Enemy::AWAV_Enemy()
{	
	PrimaryActorTick.bCanEverTick = false;

	AbilitySystemComponent = CreateDefaultSubobject<UWAV_AbilitySystemComponent>("AbilitySystemComponent");
	AttributeSet = CreateDefaultSubobject<UWAV_BaseAttributeSet>("AttributeSet");

	Tags.Add(WAVTags::Enemy);
}

UAbilitySystemComponent* AWAV_Enemy::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AWAV_Enemy::BeginPlay()
{
	Super::BeginPlay();

	// Placed instances may have overridden the Tags array; the side tag is required by damage and AI.
	Tags.AddUnique(WAVTags::Enemy);

	if (!GetAbilitySystemComponent()) return;

	GetAbilitySystemComponent()->InitAbilityActorInfo(this,this);
	OnASCInitialized.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());

	GiveStartupAbilities();
	InitializeAttributes();
	BindHealthChanged();
}

void AWAV_Enemy::HandleDeath()
{
	if (!IsAlive()) return;

	GetWorldTimerManager().ClearTimer(RotateTimerHandle);

	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->StopMovement();
	}

	Super::HandleDeath();

	SetLifeSpan(DeathLifeSpan);
}

void AWAV_Enemy::RotateToTarget_Implementation(AActor* RotateTarget)
{
	if (!RotateTarget) return;

	FVector ToTarget = RotateTarget->GetActorLocation() - GetActorLocation();
	ToTarget.Z = 0.f;
	if (ToTarget.IsNearlyZero()) return;

	RotateStartQuat = GetActorQuat();
	RotateEndQuat = FRotator(0.f, ToTarget.Rotation().Yaw, 0.f).Quaternion();

	if (RotateToTargetDuration <= KINDA_SMALL_NUMBER)
	{
		SetActorRotation(RotateEndQuat);
		return;
	}

	RotateStartTime = GetWorld()->GetTimeSeconds();
	GetWorldTimerManager().SetTimer(RotateTimerHandle, this, &ThisClass::StepRotateToTarget, 1.f / 60.f, true);
}

void AWAV_Enemy::StepRotateToTarget()
{
	const float Alpha = FMath::Clamp((GetWorld()->GetTimeSeconds() - RotateStartTime) / RotateToTargetDuration, 0.f, 1.f);
	SetActorRotation(FQuat::Slerp(RotateStartQuat, RotateEndQuat, FMath::SmoothStep(0.f, 1.f, Alpha)));

	if (Alpha >= 1.f)
	{
		GetWorldTimerManager().ClearTimer(RotateTimerHandle);
	}
}


