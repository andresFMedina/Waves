// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseCharacter.h"
#include "WAV_Enemy.generated.h"

class UAttributeSet;

UCLASS()
class WAVES_API AWAV_Enemy : public ABaseCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AWAV_Enemy();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const override { return AttributeSet; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AI")
	float AcceptanceRadius {300.f};
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AI")
	float MinAttackDelay {0.2f};
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AI")
	float MaxAttackDelay {1.f};

	/** Seconds the enemy takes to turn towards its target before attacking. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AI", meta = (ClampMin = "0.0"))
	float RotateToTargetDuration {0.25f};

	float GetRotateToTargetDuration() const { return RotateToTargetDuration; }

	virtual void RotateToTarget_Implementation(AActor* RotateTarget) override;

	/** Seconds the corpse stays in the level before being destroyed. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Death", meta = (ClampMin = "0.1"))
	float DeathLifeSpan {5.f};

protected:

	virtual void BeginPlay() override;
	virtual void HandleDeath() override;

private:
	void StepRotateToTarget();

	FTimerHandle RotateTimerHandle;
	FQuat RotateStartQuat;
	FQuat RotateEndQuat;
	float RotateStartTime = 0.f;

	UPROPERTY(VisibleAnywhere, Category = "Waves|AbilitySystem")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY(VisibleAnywhere, Category = "Waves|Attributes")
	TObjectPtr<UAttributeSet> AttributeSet;

};
