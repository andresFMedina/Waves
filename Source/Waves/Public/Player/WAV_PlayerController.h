// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "WAV_PlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
struct FGameplayTag;

UCLASS()
class WAVES_API AWAV_PlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	/** Console: chooses the level-up upgrade at Index (0-based) of the current choices. Provisional until the UI. */
	UFUNCTION(Exec, Category = "Waves|Progression")
	void WavesChooseUpgrade(int32 Index);

	/** Console (testing): grants Amount experience to the possessed pawn. */
	UFUNCTION(Exec, Category = "Waves|Progression")
	void WavesGiveXP(float Amount);

protected:
	virtual void SetupInputComponent() override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Waves|Input")
	TArray<TObjectPtr<UInputMappingContext>> InputMappingContexts;

	UPROPERTY(EditDefaultsOnly, Category = "Waves|Movement")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Waves|Movement")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Waves|Movement")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Waves|Abiities")
	TObjectPtr<UInputAction> BasicAttackAction;

	UPROPERTY(EditDefaultsOnly, Category = "Waves|Abiities")
	TObjectPtr<UInputAction> SpecialAttackAction;

	UPROPERTY(EditDefaultsOnly, Category = "Waves|Abiities")
	TObjectPtr<UInputAction> DefinitiveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Waves|Abiities")
	TObjectPtr<UInputAction> DodgeAction;


	void Jump();
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void BasicAttack();
	void SpecialAttack();
	void DefinitiveAttack();
	void Dodge();
	void ActivateAbility(const FGameplayTag& AbilityTag) const;
	
};
