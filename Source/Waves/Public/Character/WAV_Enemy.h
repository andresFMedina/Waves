// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseCharacter.h"
#include "WAV_Enemy.generated.h"

class UAttributeSet;
class UWidgetComponent;
class UWAV_AttributeWidget;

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

	/** Experience granted to the killer at CharacterLevel 1. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Experience", meta = (ClampMin = "0.0"))
	float ExperienceReward {10.f};

	/** Extra fraction of ExperienceReward per level above 1 (0.25 -> level 5 gives x2). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Experience", meta = (ClampMin = "0.0"))
	float ExperienceRewardPerLevel {0.25f};

	/** Experience this enemy grants when killed, scaled by its CharacterLevel. */
	UFUNCTION(BlueprintPure, Category = "Waves|Experience")
	float GetExperienceReward() const;

	/** Also reveals the health bar (when bHideHealthBarUntilDamaged). */
	virtual void PlayHitFeedback(AActor* DamageSource, float Damage) override;

protected:
	/** Screen-space bar above the head, showing HealthBarWidgetClass bound to this enemy. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Waves|UI")
	TObjectPtr<UWidgetComponent> HealthBarComponent;

	/** Attribute widget (Health / MaxHealth) shown by HealthBarComponent. Empty = no health bar. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|UI")
	TSubclassOf<UWAV_AttributeWidget> HealthBarWidgetClass;

	/** Height of the bar above the top of the capsule, in cm. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|UI")
	float HealthBarHeightOffset = 30.f;

	/** Keeps the bar hidden until the first hit, so full-health enemies don't clutter the screen. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|UI")
	bool bHideHealthBarUntilDamaged = true;

	virtual void BeginPlay() override;
	virtual void HandleDeath() override;

private:
	/** Positions the bar above the capsule, creates HealthBarWidgetClass and binds it to this enemy. */
	void InitHealthBar();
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
