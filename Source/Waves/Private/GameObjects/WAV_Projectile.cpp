// Fill out your copyright notice in the Description page of Project Settings.


#include "GameObjects/WAV_Projectile.h"

#include "GameFramework/ProjectileMovementComponent.h"


// Sets default values
AWAV_Projectile::AWAV_Projectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovementComponent");	
}



