// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/WAV_GameplayAbility.h"
#include "WAV_DamageAbility.generated.h"

/**
 * Base for melee attacks. While active, listens for DamageEventTag (sent by ANS_MeleeTrace in the attack montage)
 * and applies BaseDamage (scaled by the avatar's AttackPower) to the event's Target.
 * The Blueprint child only has to play the montage and end the ability.
 */
UCLASS(Abstract)
class WAVES_API UWAV_DamageAbility : public UWAV_GameplayAbility
{
	GENERATED_BODY()

public:
	UWAV_DamageAbility();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	/** Damage of each hit before the AttackPower multiplier. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Damage", meta = (ClampMin = "0.0"))
	float BaseDamage = 10.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Damage")
	FGameplayTag DamageEventTag;

	/** Applies BaseDamage from the avatar to Target. Returns true if it was applied. */
	UFUNCTION(BlueprintCallable, Category = "Waves|Damage")
	bool ApplyDamageTo(AActor* Target);

protected:
	/** Called after damage was applied to Target (FX, sounds, hitstop...). */
	UFUNCTION(BlueprintImplementableEvent, Category = "Waves|Damage")
	void OnDamageApplied(AActor* Target, const FGameplayEventData& Payload);

private:
	UFUNCTION()
	void OnDamageEvent(FGameplayEventData Payload);
};
