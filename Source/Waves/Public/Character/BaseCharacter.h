// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "BaseCharacter.generated.h"

class UGameplayAbility;
class UGameplayEffect;
UCLASS(Abstract)
class WAVES_API ABaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:	
	ABaseCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const;

protected:

	void GiveStartupAbilities();
	void InitializeAbilities() const;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Waves|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;
	UPROPERTY(EditDefaultsOnly, Category = "Waves|Effects")
	TSubclassOf<UGameplayEffect> InitAttributesEffect;
};
