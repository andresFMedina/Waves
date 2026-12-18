// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WAV_PlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/Character.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Character/BaseCharacter.h"
#include "Progression/WAV_ProgressionComponent.h"
#include "Utils/GameplayTags.h"
#include "Utils/WAV_BlueprintLibrary.h"

void AWAV_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (auto InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		for (auto Context: InputMappingContexts)
		{
			InputSubsystem->AddMappingContext(Context, 0);
		}

		UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent);

		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ThisClass::Jump);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ThisClass::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::Look);
		EnhancedInputComponent->BindAction(BasicAttackAction, ETriggerEvent::Triggered, this, &ThisClass::BasicAttack);
		EnhancedInputComponent->BindAction(SpecialAttackAction, ETriggerEvent::Triggered, this, &ThisClass::SpecialAttack);
		EnhancedInputComponent->BindAction(DefinitiveAction, ETriggerEvent::Triggered, this, &ThisClass::DefinitiveAttack);
		EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Triggered, this, &ThisClass::Dodge);
		
	}
}

void AWAV_PlayerController::WavesChooseUpgrade(int32 Index)
{
	if (UWAV_ProgressionComponent* Progression = UWAV_ProgressionComponent::FindProgressionComponent(this))
	{
		Progression->ChooseUpgrade(Index);
	}
}

void AWAV_PlayerController::WavesGiveXP(float Amount)
{
	UWAV_BlueprintLibrary::GrantExperience(GetPawn(), Amount);
}

void AWAV_PlayerController::Jump()
{
	if (!GetCharacter()) return;

	GetCharacter()->Jump();
}

void AWAV_PlayerController::Move(const FInputActionValue& Value)
{
	if (!GetCharacter()) return;

	const FVector2D MovementVector = Value.Get<FVector2D>();

	const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	GetPawn()->AddMovementInput(ForwardDirection, MovementVector.X);
	GetPawn()->AddMovementInput(RightDirection, MovementVector.Y);	
}

void AWAV_PlayerController::Look(const FInputActionValue& Value)
{
	if (!GetPawn()) return;
	const FVector2D LookAxisVector = Value.Get<FVector2D>();

	AddYawInput(LookAxisVector.X);
	AddPitchInput(LookAxisVector.Y);
}

void AWAV_PlayerController::BasicAttack()
{
	ActivateAbility(WavesTags::WavesAbilities::BasicAttack);
}

void AWAV_PlayerController::SpecialAttack()
{
	ActivateAbility(WavesTags::WavesAbilities::SpecialAttack);
}

void AWAV_PlayerController::DefinitiveAttack()
{
	ActivateAbility(WavesTags::WavesAbilities::Definitive);
}

void AWAV_PlayerController::Dodge()
{
	ActivateAbility(WavesTags::WavesAbilities::Dodge);
}

void AWAV_PlayerController::ActivateAbility(const FGameplayTag& AbilityTag) const
{
	const ABaseCharacter* BaseCharacter = Cast<ABaseCharacter>(GetPawn());
	if (BaseCharacter && !BaseCharacter->IsAlive()) return;

	const auto AbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn());
	if (!AbilitySystemComponent) return;

	AbilitySystemComponent->TryActivateAbilitiesByTag(AbilityTag.GetSingleTagContainer());
}
