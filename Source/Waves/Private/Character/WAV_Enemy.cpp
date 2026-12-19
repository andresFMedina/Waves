// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WAV_Enemy.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/WAV_AbilitySystemComponent.h"
#include "AbilitySystem/AttributeSet/WAV_BaseAttributeSet.h"
#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/WidgetComponent.h"
#include "UI/WAV_AttributeWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Utils/WAV_BlueprintLibrary.h"


// Sets default values
AWAV_Enemy::AWAV_Enemy()
{	
	PrimaryActorTick.bCanEverTick = false;

	AbilitySystemComponent = CreateDefaultSubobject<UWAV_AbilitySystemComponent>("AbilitySystemComponent");
	AttributeSet = CreateDefaultSubobject<UWAV_BaseAttributeSet>("AttributeSet");

	HealthBarComponent = CreateDefaultSubobject<UWidgetComponent>("HealthBarComponent");
	HealthBarComponent->SetupAttachment(GetRootComponent());
	HealthBarComponent->SetWidgetSpace(EWidgetSpace::Screen);
	HealthBarComponent->SetDrawSize(FVector2D(110.f, 12.f));
	HealthBarComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HealthBarComponent->SetGenerateOverlapEvents(false);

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
	BindAttributeCallbacks();

	InitHealthBar();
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

	if (HealthBarComponent)
	{
		HealthBarComponent->SetVisibility(false);
	}

	SetLifeSpan(DeathLifeSpan);

	// Experience goes to the killer when it is on the player's side, otherwise to the (single) local player.
	AActor* Killer = GetLastDamageInstigator();
	if (!Killer || !Killer->ActorHasTag(WAVTags::Player))
	{
		Killer = UGameplayStatics::GetPlayerPawn(this, 0);
	}
	UWAV_BlueprintLibrary::GrantExperience(Killer, GetExperienceReward());
}

float AWAV_Enemy::GetExperienceReward() const
{
	return ExperienceReward * (1.f + ExperienceRewardPerLevel * (GetCharacterLevel() - 1.f));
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



void AWAV_Enemy::InitHealthBar()
{
	if (!HealthBarComponent) return;

	if (!HealthBarWidgetClass)
	{
		HealthBarComponent->SetVisibility(false);
		return;
	}

	const float HalfHeight = GetCapsuleComponent() ? GetCapsuleComponent()->GetScaledCapsuleHalfHeight() : 90.f;
	HealthBarComponent->SetRelativeLocation(FVector(0.f, 0.f, HalfHeight + HealthBarHeightOffset));
	HealthBarComponent->SetWidgetClass(HealthBarWidgetClass);
	HealthBarComponent->InitWidget();

	if (UWAV_AttributeWidget* HealthBar = Cast<UWAV_AttributeWidget>(HealthBarComponent->GetUserWidgetObject()))
	{
		HealthBar->bBindToOwningPlayer = false;
		HealthBar->BindToActor(this);
	}

	HealthBarComponent->SetVisibility(!bHideHealthBarUntilDamaged);
}

void AWAV_Enemy::PlayHitFeedback(AActor* DamageSource, float Damage)
{
	Super::PlayHitFeedback(DamageSource, Damage);

	if (HealthBarComponent && HealthBarWidgetClass && IsAlive())
	{
		HealthBarComponent->SetVisibility(true);
	}
}
