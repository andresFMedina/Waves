// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/WAV_GameplayAbility.h"
#include "WAV_AreaBurstAbility.generated.h"

class UGameplayEffect;
class UNiagaraSystem;

/**
 * Area attack around the avatar (Aurora's ice explosion, GA_Definitive).
 * While active, waits for BurstEventTag (sent by AN_SendGameplayEvent in the montage) and then hits every
 * living hostile pawn overlapping a sphere of Radius: BaseDamage * AttackPower plus SlowEffect.
 * The Blueprint child only has to play the montage and end the ability.
 */
UCLASS(Abstract)
class WAVES_API UWAV_AreaBurstAbility : public UWAV_GameplayAbility
{
	GENERATED_BODY()

public:
	UWAV_AreaBurstAbility();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	/** Damage to each target before the AttackPower multiplier. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AreaBurst", meta = (ClampMin = "0.0"))
	float BaseDamage = 40.f;

	/** Sphere radius around the avatar, in cm. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AreaBurst", meta = (ClampMin = "0.0"))
	float Radius = 600.f;

	/** Applied to every target that survives the damage (UWAV_SlowEffect when empty). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AreaBurst")
	TSubclassOf<UGameplayEffect> SlowEffect;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AreaBurst")
	FGameplayTag BurstEventTag;

	/** Niagara system spawned at the avatar's feet on each burst (before OnBurst). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AreaBurst")
	TObjectPtr<UNiagaraSystem> BurstFX;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AreaBurst", meta = (ClampMin = "0.0"))
	float BurstFXScale = 1.f;

	/** Draws the sphere for a couple of seconds on each burst. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|AreaBurst")
	bool bDrawDebug = false;

	/** Hits the area now. Returns the actors that took damage. */
	UFUNCTION(BlueprintCallable, Category = "Waves|AreaBurst")
	TArray<AActor*> PerformBurst();

protected:
	/** Called after each burst (FX, sounds, camera shake...). */
	UFUNCTION(BlueprintImplementableEvent, Category = "Waves|AreaBurst")
	void OnBurst(const FVector& Center, const TArray<AActor*>& HitActors);

private:
	UFUNCTION()
	void OnBurstEvent(FGameplayEventData Payload);
};
