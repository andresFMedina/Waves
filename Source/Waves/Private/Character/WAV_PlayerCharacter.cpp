// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WAV_PlayerCharacter.h"

#include "AbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Player/WAV_PlayerState.h"
#include "Containers/Ticker.h"
#include "Feedback/WAV_HitCameraShake.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/WorldSettings.h"


// Sets default values
AWAV_PlayerCharacter::AWAV_PlayerCharacter()
{	
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationPitch = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.2f;
	GetCharacterMovement()->MaxWalkSpeed = 600.0f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 200.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>("CameraBoom");
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 600.f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>("FollowCamera");
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	
	Tags.Add(WAVTags::Player);

	// Don't cut Aurora's own attacks/dodge short every time an enemy lands a hit.
	bHitReactInterruptsMontages = false;

	HitDealtCameraShake = UWAV_HitCameraShake::StaticClass();
	HitTakenCameraShake = UWAV_HitCameraShake::StaticClass();
}

UAbilitySystemComponent* AWAV_PlayerCharacter::GetAbilitySystemComponent() const
{
	AWAV_PlayerState* WavesPlayerState = Cast<AWAV_PlayerState>(GetPlayerState());
	if (!WavesPlayerState) return nullptr;
	
	return WavesPlayerState->GetAbilitySystemComponent();
}

UAttributeSet* AWAV_PlayerCharacter::GetAttributeSet() const
{
	const AWAV_PlayerState* WavesPlayerState = Cast<AWAV_PlayerState>(GetPlayerState());
	return WavesPlayerState ? WavesPlayerState->GetAttributeSet() : nullptr;
}

void AWAV_PlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!GetAbilitySystemComponent()) return;

	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(), this);
	OnASCInitialized.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());
	
	GiveStartupAbilities();
	InitializeAttributes();
	BindAttributeCallbacks();
}



void AWAV_PlayerCharacter::PlayHitFeedback(AActor* DamageSource, float Damage)
{
	Super::PlayHitFeedback(DamageSource, Damage);
	PlayCameraShake(HitTakenCameraShake, HitTakenShakeScale);
}

void AWAV_PlayerCharacter::NotifyDamageDealt(AActor* Target, float Damage)
{
	PlayCameraShake(HitDealtCameraShake, HitDealtShakeScale);
	StartHitstop(HitstopDuration);
}

void AWAV_PlayerCharacter::PlayCameraShake(TSubclassOf<UCameraShakeBase> ShakeClass, float Scale) const
{
	if (!ShakeClass || Scale <= 0.f) return;

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (PC->IsLocalController())
		{
			PC->ClientStartCameraShake(ShakeClass, Scale);
		}
	}
}

void AWAV_PlayerCharacter::StartHitstop(float Duration)
{
	if (bHitstopActive || Duration <= 0.f || HitstopTimeDilation >= 1.f) return;

	AWorldSettings* WorldSettings = GetWorldSettings();
	if (!WorldSettings) return;

	bHitstopActive = true;
	WorldSettings->SetTimeDilation(HitstopTimeDilation);

	// Real-time ticker: world timers would be slowed down by the dilation itself (and stopped by a pause).
	TWeakObjectPtr<AWAV_PlayerCharacter> WeakThis(this);
	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([WeakThis](float)
	{
		if (WeakThis.IsValid())
		{
			WeakThis->EndHitstop();
		}
		return false;
	}), Duration);
}

void AWAV_PlayerCharacter::EndHitstop()
{
	if (!bHitstopActive) return;
	bHitstopActive = false;

	if (AWorldSettings* WorldSettings = GetWorldSettings())
	{
		WorldSettings->SetTimeDilation(1.f);
	}
}

void AWAV_PlayerCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	EndHitstop();
	Super::EndPlay(EndPlayReason);
}
