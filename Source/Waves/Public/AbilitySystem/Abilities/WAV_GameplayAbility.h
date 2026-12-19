// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "WAV_GameplayAbility.generated.h"

/**
 * Base for every Waves ability.
 * - Commits itself on activation (bCommitOnActivate), so the Blueprint graph does not need a CommitAbility node.
 * - Cooldown: when CooldownDuration > 0, commit applies CooldownEffectClass (UWAV_CooldownEffect by default)
 *   for CooldownDuration * (1 - owner's CooldownReduction) seconds, granting CooldownTags to the owner.
 *   While any of CooldownTags is on the owner the ability cannot be activated.
 * Query the remaining time with UWAV_BlueprintLibrary::GetAbilityCooldown.
 */
UCLASS(Abstract)
class WAVES_API UWAV_GameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UWAV_GameplayAbility();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual const FGameplayTagContainer* GetCooldownTags() const override;
	virtual void ApplyCooldown(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const override;

	/** Base cooldown in seconds (0 = no cooldown). Reduced by the owner's CooldownReduction attribute. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Cooldown", meta = (ClampMin = "0.0"))
	float CooldownDuration = 0.f;

	/** Tags granted to the owner while the cooldown runs (one per ability, e.g. WavesTags.Cooldown.Dodge). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Cooldown")
	FGameplayTagContainer CooldownTags;

	/**
	 * Duration effect applied as cooldown (SetByCaller duration WavesTags.Data.Cooldown, CooldownTags added dynamically).
	 * Kept apart from CooldownGameplayEffectClass, which the Blueprint compiler requires to grant static tags.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Cooldown")
	TSubclassOf<UGameplayEffect> CooldownEffectClass;

	/** Commit (apply cooldown/cost) before the Blueprint ActivateAbility event runs. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Cooldown")
	bool bCommitOnActivate = true;

	/** CooldownDuration after the owner's CooldownReduction (seconds). */
	UFUNCTION(BlueprintPure, Category = "Waves|Cooldown")
	float GetEffectiveCooldownDuration() const;

	/** BaseDuration * (1 - CooldownReduction of ASC); CooldownReduction clamped to [0, 0.95], 0 if ASC has none. */
	static float ComputeCooldownDuration(float BaseDuration, const UAbilitySystemComponent* ASC);
};
