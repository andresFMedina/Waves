// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "BaseCharacter.generated.h"

namespace WAVTags
{
	extern WAVES_API const FName Player;
}

struct FOnAttributeChangeData;
class UAttributeSet;
class UAbilitySystemComponent;
class UGameplayAbility;
class UGameplayEffect;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FASCInitialized, UAbilitySystemComponent*, ASC, UAttributeSet*, AS);

UCLASS(Abstract)
class WAVES_API ABaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:	
	ABaseCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const {return nullptr;}

	UPROPERTY(BlueprintAssignable)
	FASCInitialized OnASCInitialized;

	bool IsAlive() const {return bIsAlive;}

	void SetIsAlive(const bool bAlive) {bIsAlive = bAlive;}

	/** Turns the character to face RotateTarget (yaw only). Base version snaps instantly; Blueprints may override. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Waves|Movement")
	void RotateToTarget(AActor* RotateTarget);
	

protected:

	void GiveStartupAbilities();
	void ApplyGameplayEffect(TSubclassOf<UGameplayEffect> GE_ToApply, float Level = 1.f) const;
	void InitializeAttributes() const;

	void OnHealthChanged(const FOnAttributeChangeData& Data);
	virtual void HandleDeath();

private:
	UPROPERTY(EditDefaultsOnly, Category = "Waves|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;
	UPROPERTY(EditDefaultsOnly, Category = "Waves|Effects")
	TSubclassOf<UGameplayEffect> InitAttributesEffect;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|Death", meta = (AllowPrivateAccess = "true"))
	bool bIsAlive = true;
};
