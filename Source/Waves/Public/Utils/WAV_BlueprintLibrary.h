// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "WAV_BlueprintLibrary.generated.h"

UENUM(BlueprintType)
enum Waves_EHitDirection : uint8
{
	HD_Left,
	HD_Right,
	HD_Forward,
	HD_Back,
};

USTRUCT(BlueprintType)
struct FClosestActorWithTagResult
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite)
	TWeakObjectPtr<AActor> Actor;

	UPROPERTY(BlueprintReadWrite)
	float Distance{0.f}; 
};

class UGameplayEffect;

UCLASS()
class WAVES_API UWAV_BlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintPure)
	static Waves_EHitDirection GetHitDirection(const FVector& TargetForward, const FVector& ToInstigator);

	UFUNCTION(BlueprintPure)
	static FName GetHitDirectionName(const Waves_EHitDirection HitDirection);
	
	UFUNCTION(BlueprintPure)
	static FName GetDashDirectionName(const FVector& LastInputDirection);
	
	UFUNCTION(BlueprintCallable, Category = "WAV_BlueprintLibrary")
	static FClosestActorWithTagResult FindClosestActorWithTag(const UObject* WorldContextObject, const FVector& Origin, const FName& Tag);

	/** True when A and B belong to opposite sides (actor tags "Player" / "Enemy"). */
	UFUNCTION(BlueprintPure, Category = "Waves|Damage")
	static bool AreHostile(const AActor* A, const AActor* B);

	/** AttackPower attribute of Actor's ability system, or 1 if it has none. */
	UFUNCTION(BlueprintPure, Category = "Waves|Damage")
	static float GetAttackPower(const AActor* Actor);

	/**
	 * Applies the damage effect from Source to Target: BaseDamage * Source.AttackPower.
	 * Ignores allies, dead targets and targets without an ability system. Sends the HitReact event to a surviving target.
	 * @return true if damage was applied.
	 */
	UFUNCTION(BlueprintCallable, Category = "Waves|Damage")
	static bool ApplyDamage(AActor* Source, AActor* Target, float BaseDamage);

	/**
	 * Adds Amount to Recipient's CurrentExperience through UWAV_ExperienceEffect (may level it up).
	 * @return false if Recipient has no player attribute set or Amount <= 0.
	 */
	UFUNCTION(BlueprintCallable, Category = "Waves|Progression")
	static bool GrantExperience(AActor* Recipient, float Amount);

	/**
	 * Applies SlowEffect (UWAV_SlowEffect when null) from Source to a living, hostile Target,
	 * granting WavesTags.Status.Slowed while it lasts.
	 * @return true if the effect was applied.
	 */
	UFUNCTION(BlueprintCallable, Category = "Waves|Damage")
	static bool ApplySlow(AActor* Source, AActor* Target, TSubclassOf<UGameplayEffect> SlowEffect);

	/**
	 * Cooldown of the ability that Actor owns with asset tag AbilityTag (e.g. WavesTags.WavesAbilities.Dodge).
	 * @param TimeRemaining seconds left (0 when ready).
	 * @param CooldownDuration total duration of the running cooldown (0 when ready).
	 * @return true while the ability is on cooldown.
	 */
	UFUNCTION(BlueprintPure, Category = "Waves|Cooldown")
	static bool GetAbilityCooldown(const AActor* Actor, FGameplayTag AbilityTag, float& TimeRemaining, float& CooldownDuration);

	/** Same as GetAbilityCooldown, but looks up the cooldown directly by its tags (e.g. WavesTags.Cooldown.Dodge). */
	UFUNCTION(BlueprintPure, Category = "Waves|Cooldown")
	static bool GetCooldownRemainingForTags(const AActor* Actor, const FGameplayTagContainer& CooldownTags, float& TimeRemaining, float& CooldownDuration);
};
