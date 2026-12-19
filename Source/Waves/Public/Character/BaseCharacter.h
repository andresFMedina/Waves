// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "BaseCharacter.generated.h"

namespace WAVTags
{
	extern WAVES_API const FName Player;
	extern WAVES_API const FName Enemy;
}

struct FOnAttributeChangeData;
class UAnimSequenceBase;
class UAttributeSet;
class UAbilitySystemComponent;
class UGameplayAbility;
class UGameplayEffect;
class UMaterialInterface;
class UNiagaraSystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FASCInitialized, UAbilitySystemComponent*, ASC, UAttributeSet*, AS);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FCharacterDied, ABaseCharacter*, DeadCharacter);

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

	/** Broadcast once, when Health reaches 0. */
	UPROPERTY(BlueprintAssignable, Category = "Waves|Death")
	FCharacterDied OnDeath;

	UFUNCTION(BlueprintPure, Category = "Waves|Death")
	bool IsAlive() const {return bIsAlive;}

	void SetIsAlive(const bool bAlive) {bIsAlive = bAlive;}

	/** Level used for InitAttributesEffect. Set it before BeginPlay (e.g. with a deferred spawn) for it to apply. */
	UFUNCTION(BlueprintCallable, Category = "Waves|Attributes")
	void SetCharacterLevel(float NewLevel) {CharacterLevel = FMath::Max(1.f, NewLevel);}

	UFUNCTION(BlueprintPure, Category = "Waves|Attributes")
	float GetCharacterLevel() const {return CharacterLevel;}

	/** Instigator of the last damage that reduced Health (e.g. the killer once dead). May be null. */
	UFUNCTION(BlueprintPure, Category = "Waves|Death")
	AActor* GetLastDamageInstigator() const {return LastDamageInstigator.Get();}

	/** Turns the character to face RotateTarget (yaw only). Base version snaps instantly; Blueprints may override. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Waves|Movement")
	void RotateToTarget(AActor* RotateTarget);

	/**
	 * Hit feedback on the damaged character: spawns HitImpactFX facing DamageSource and flashes the mesh
	 * with HitFlashMaterial (overlay). Called by UWAV_BlueprintLibrary::ApplyDamage, also on the killing hit.
	 */
	UFUNCTION(BlueprintCallable, Category = "Waves|HitFeedback")
	virtual void PlayHitFeedback(AActor* DamageSource, float Damage);

	/** Point on the capsule facing Source, around chest height. */
	UFUNCTION(BlueprintPure, Category = "Waves|HitFeedback")
	FVector GetHitImpactLocation(const AActor* Source) const;


protected:

	void GiveStartupAbilities();
	void ApplyGameplayEffect(TSubclassOf<UGameplayEffect> GE_ToApply, float Level = 1.f) const;
	void InitializeAttributes() const;

	/**
	 * Subscribes to the Health and MoveSpeedMultiplier attributes (only once) and applies the current speed multiplier.
	 * Call after the ASC actor info is initialized.
	 */
	void BindAttributeCallbacks();

	void OnHealthChanged(const FOnAttributeChangeData& Data);
	void OnMoveSpeedMultiplierChanged(const FOnAttributeChangeData& Data);
	void ApplyMoveSpeedMultiplier(float Multiplier);

	/** Disables collision/movement, cancels abilities, plays DeathAnimation (or ragdolls) and broadcasts OnDeath. */
	virtual void HandleDeath();
	virtual void PlayHitReact();

	/** Plays a montage, or a sequence as a dynamic montage on AnimSlotName. Returns its length (0 if not played). */
	float PlayAnimationOnSlot(UAnimSequenceBase* Animation, float BlendOutTime = 0.25f);

	/** Montage or sequence played on death. If empty the mesh ragdolls. */
	UPROPERTY(EditDefaultsOnly, Category = "Waves|Death")
	TObjectPtr<UAnimSequenceBase> DeathAnimation;

	/** Montage or sequence played when damaged and still alive. */
	UPROPERTY(EditDefaultsOnly, Category = "Waves|Death")
	TObjectPtr<UAnimSequenceBase> HitReactAnimation;

	/** Slot used when DeathAnimation / HitReactAnimation are plain sequences. Must exist in the Anim Blueprint. */
	UPROPERTY(EditDefaultsOnly, Category = "Waves|Death")
	FName AnimSlotName = TEXT("DefaultSlot");

	/** If false, the hit react is skipped while another montage (e.g. an attack) is playing. */
	UPROPERTY(EditDefaultsOnly, Category = "Waves|Death")
	bool bHitReactInterruptsMontages = true;

	/** Minimum seconds between two hit reacts. */
	UPROPERTY(EditDefaultsOnly, Category = "Waves|Death", meta = (ClampMin = "0.0"))
	float HitReactCooldown = 0.4f;

	/** Called after the built-in hit feedback (extra FX or sounds in Blueprints). */
	UFUNCTION(BlueprintImplementableEvent, Category = "Waves|HitFeedback")
	void OnHitFeedback(AActor* DamageSource, float Damage, FVector ImpactLocation);

	/** Niagara system spawned where the hit lands. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|HitFeedback")
	TObjectPtr<UNiagaraSystem> HitImpactFX;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|HitFeedback", meta = (ClampMin = "0.0"))
	float HitImpactFXScale = 1.f;

	/** Overlay material shown on the mesh for HitFlashDuration seconds after each hit. Empty = no flash. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|HitFeedback")
	TObjectPtr<UMaterialInterface> HitFlashMaterial;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|HitFeedback", meta = (ClampMin = "0.0"))
	float HitFlashDuration = 0.12f;

	/** Level of InitAttributesEffect (curve-scaled magnitudes). The wave game mode sets it on spawned enemies. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Attributes", meta = (ClampMin = "1.0"))
	float CharacterLevel = 1.f;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Waves|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;
	UPROPERTY(EditDefaultsOnly, Category = "Waves|Effects")
	TSubclassOf<UGameplayEffect> InitAttributesEffect;

	UPROPERTY(BlueprintReadOnly, Category = "Waves|Death", meta = (AllowPrivateAccess = "true"))
	bool bIsAlive = true;

	FDelegateHandle HealthChangedHandle;
	FDelegateHandle MoveSpeedChangedHandle;
	TWeakObjectPtr<AActor> LastDamageInstigator;
	/** MaxWalkSpeed before MoveSpeedMultiplier, captured when the attribute callbacks are bound. */
	float BaseMaxWalkSpeed = 0.f;
	float LastHitReactTime = -1000.f;
	FTimerHandle DeathPoseTimerHandle;

	void EndHitFlash();
	FTimerHandle HitFlashTimerHandle;
	/** Overlay material the mesh had before the flash started. */
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> OverlayBeforeFlash;
	bool bHitFlashActive = false;
};
