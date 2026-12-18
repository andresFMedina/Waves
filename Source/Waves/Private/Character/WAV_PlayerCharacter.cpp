// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WAV_PlayerCharacter.h"

#include "AbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Player/WAV_PlayerState.h"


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



