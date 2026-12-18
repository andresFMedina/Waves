// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WAV_EnemySpawnPoint.h"

#include "Character/WAV_Enemy.h"
#include "Components/ArrowComponent.h"
#include "Components/BillboardComponent.h"
#include "Components/CapsuleComponent.h"

AWAV_EnemySpawnPoint::AWAV_EnemySpawnPoint()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

#if WITH_EDITORONLY_DATA
	Arrow = CreateEditorOnlyDefaultSubobject<UArrowComponent>(TEXT("Arrow"));
	if (Arrow)
	{
		Arrow->SetupAttachment(SceneRoot);
		Arrow->ArrowColor = FColor::Red;
		Arrow->SetRelativeLocation(FVector(0.f, 0.f, 50.f));
	}

	Billboard = CreateEditorOnlyDefaultSubobject<UBillboardComponent>(TEXT("Billboard"));
	if (Billboard)
	{
		Billboard->SetupAttachment(SceneRoot);
		Billboard->SetRelativeLocation(FVector(0.f, 0.f, 50.f));
	}
#endif
}

FTransform AWAV_EnemySpawnPoint::GetSpawnTransform(TSubclassOf<AWAV_Enemy> EnemyClass) const
{
	const FVector2D Offset = FMath::RandPointInCircle(SpawnRadius);
	FVector Location = GetActorLocation() + FVector(Offset.X, Offset.Y, 0.f);

	if (EnemyClass)
	{
		const AWAV_Enemy* EnemyCDO = EnemyClass->GetDefaultObject<AWAV_Enemy>();
		if (const UCapsuleComponent* Capsule = EnemyCDO ? EnemyCDO->GetCapsuleComponent() : nullptr)
		{
			Location.Z += Capsule->GetScaledCapsuleHalfHeight();
		}
	}

	return FTransform(FRotator(0.f, GetActorRotation().Yaw, 0.f), Location);
}
