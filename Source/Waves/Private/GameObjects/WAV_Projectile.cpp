// Fill out your copyright notice in the Description page of Project Settings.


#include "GameObjects/WAV_Projectile.h"

#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "Utils/WAV_BlueprintLibrary.h"


AWAV_Projectile::AWAV_Projectile()
{
	PrimaryActorTick.bCanEverTick = false;
	InitialLifeSpan = 5.f;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>("CollisionSphere");
	CollisionSphere->InitSphereRadius(20.f);
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionSphere->SetCollisionObjectType(ECC_WorldDynamic);
	CollisionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionSphere->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	CollisionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	CollisionSphere->SetGenerateOverlapEvents(true);
	CollisionSphere->SetNotifyRigidBodyCollision(true);
	CollisionSphere->CanCharacterStepUpOn = ECB_No;
	SetRootComponent(CollisionSphere);

	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovementComponent");
	ProjectileMovementComponent->SetUpdatedComponent(CollisionSphere);
}

AActor* AWAV_Projectile::GetDamageSource() const
{
	return GetInstigator() ? GetInstigator() : GetOwner();
}

void AWAV_Projectile::BeginPlay()
{
	Super::BeginPlay();

	if (!GetInstigator())
	{
		SetInstigator(Cast<APawn>(GetOwner()));
	}
	if (AActor* Source = GetDamageSource())
	{
		CollisionSphere->IgnoreActorWhenMoving(Source, true);
	}

	CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnSphereBeginOverlap);
	CollisionSphere->OnComponentHit.AddDynamic(this, &ThisClass::OnSphereHit);
}

void AWAV_Projectile::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bImpacted || !OtherActor || OtherActor == this) return;

	if (UWAV_BlueprintLibrary::ApplyDamage(GetDamageSource(), OtherActor, BaseDamage))
	{
		Impact(OtherActor);
	}
}

void AWAV_Projectile::OnSphereHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (bImpacted) return;
	Impact(OtherActor);
}

void AWAV_Projectile::Impact(AActor* HitActor)
{
	bImpacted = true;
	if (ImpactFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactFX, GetActorLocation(), GetActorRotation(), FVector(ImpactFXScale));
	}
	OnImpact(HitActor, GetActorLocation());
	Destroy();
}
