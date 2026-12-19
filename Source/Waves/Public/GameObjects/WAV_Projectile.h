// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WAV_Projectile.generated.h"

class UProjectileMovementComponent;
class USphereComponent;
class UNiagaraSystem;

/**
 * Base projectile: a collision sphere moved by a ProjectileMovementComponent.
 * Damages the first hostile actor it overlaps (via UWAV_BlueprintLibrary::ApplyDamage, scaled by the
 * instigator's AttackPower) and is destroyed when it hits that actor or the world.
 * Spawn it with Owner (and ideally Instigator) set to the attacker: that actor is the damage source.
 */
UCLASS()
class WAVES_API AWAV_Projectile : public AActor
{
	GENERATED_BODY()

public:
	AWAV_Projectile();

	/** Damage before the source's AttackPower multiplier. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Waves|Projectile", meta = (ExposeOnSpawn = "true", ClampMin = "0.0"))
	float BaseDamage = 20.f;

	/** Niagara system spawned where the projectile impacts (walls included), before OnImpact. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Projectile")
	TObjectPtr<UNiagaraSystem> ImpactFX;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Waves|Projectile", meta = (ClampMin = "0.0"))
	float ImpactFXScale = 1.f;

	/** Actor credited with the damage: Instigator if set, otherwise Owner. */
	UFUNCTION(BlueprintPure, Category = "Waves|Projectile")
	AActor* GetDamageSource() const;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnSphereHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	/** Called right before the projectile is destroyed by an impact. Use it for FX/sound in Blueprints. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Waves|Projectile")
	void OnImpact(AActor* HitActor, const FVector& ImpactLocation);

private:
	void Impact(AActor* HitActor);

	UPROPERTY(VisibleAnywhere, Category="Waves|Projectile")
	TObjectPtr<USphereComponent> CollisionSphere;

	UPROPERTY(VisibleAnywhere, Category="Waves|Projectile")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovementComponent;

	bool bImpacted = false;
};
