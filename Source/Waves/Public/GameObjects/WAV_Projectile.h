// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WAV_Projectile.generated.h"

class UProjectileMovementComponent;

UCLASS()
class WAVES_API AWAV_Projectile : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AWAV_Projectile();

private:
	UPROPERTY(VisibleAnywhere, Category="Waves|Projectile")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovementComponent;
};
