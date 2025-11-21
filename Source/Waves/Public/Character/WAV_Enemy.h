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

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AI")
	float AcceptanceRadius {300.f};
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AI")
	float MinAttackDelay {0.2f};
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AI")
	float MaxAttackDelay {1.f};

	UFUNCTION(BlueprintImplementableEvent)
	float GetTimelineLength();

protected:

	virtual void BeginPlay() override;
	virtual void HandleDeath() override;
	
	UPROPERTY(VisibleAnywhere, Category = "Waves|AbilitySystem")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	UPROPERTY(VisibleAnywhere, Category = "Waves|Attributes")
	TObjectPtr<UAttributeSet> AttributeSet;

};
