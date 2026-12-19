// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/BaseCharacter.h"
#include "WAV_PlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UCameraShakeBase;

UCLASS()
class WAVES_API AWAV_PlayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()

public:	
	AWAV_PlayerCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const override;

	virtual void PossessedBy(AController* NewController) override;

	/** Adds the "hit taken" camera shake to the base hit feedback. */
	virtual void PlayHitFeedback(AActor* DamageSource, float Damage) override;

	/** Feedback for a hit Aurora lands (melee, projectile or burst): small camera shake and a short hitstop. */
	UFUNCTION(BlueprintCallable, Category = "Waves|HitFeedback")
	void NotifyDamageDealt(AActor* Target, float Damage);

	/** Freezes the world for Duration real seconds (global time dilation). Ignored while one is running. */
	UFUNCTION(BlueprintCallable, Category = "Waves|HitFeedback")
	void StartHitstop(float Duration);

protected:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|HitFeedback")
	TSubclassOf<UCameraShakeBase> HitDealtCameraShake;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|HitFeedback", meta = (ClampMin = "0.0"))
	float HitDealtShakeScale = 0.6f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|HitFeedback")
	TSubclassOf<UCameraShakeBase> HitTakenCameraShake;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|HitFeedback", meta = (ClampMin = "0.0"))
	float HitTakenShakeScale = 1.5f;

	/** Real seconds the world freezes when Aurora lands a hit (0 = no hitstop). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|HitFeedback", meta = (ClampMin = "0.0", ClampMax = "0.3"))
	float HitstopDuration = 0.065f;

	/** Global time dilation during the hitstop. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|HitFeedback", meta = (ClampMin = "0.01", ClampMax = "1.0"))
	float HitstopTimeDilation = 0.05f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Camera, meta=(AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> CameraBoom;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Camera, meta=(AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> FollowCamera;

private:
	void PlayCameraShake(TSubclassOf<UCameraShakeBase> ShakeClass, float Scale) const;
	void EndHitstop();

	FTimerHandle HitstopTimerHandle;
	bool bHitstopActive = false;

};
