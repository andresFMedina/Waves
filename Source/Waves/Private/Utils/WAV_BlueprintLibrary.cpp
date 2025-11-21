// Fill out your copyright notice in the Description page of Project Settings.


#include "Utils/WAV_BlueprintLibrary.h"

#include "Character/BaseCharacter.h"
#include "Kismet/GameplayStatics.h"

Waves_EHitDirection UWAV_BlueprintLibrary::GetHitDirection(const FVector& TargetForward, const FVector& ToInstigator)
{
	const float Dot = FVector::DotProduct(TargetForward, ToInstigator);
	if (Dot < -0.5f)
	{
		return Waves_EHitDirection::HD_Back;
	}
	if (Dot < 0.5f)
	{
		//Either Left or Right
		const FVector Cross = FVector::CrossProduct(TargetForward, ToInstigator);
		if (Cross.Z < 0.f)
		{
			return Waves_EHitDirection::HD_Left;
		}
		return Waves_EHitDirection::HD_Right;
	}

	return Waves_EHitDirection::HD_Forward;
}

FName UWAV_BlueprintLibrary::GetHitDirectionName(const Waves_EHitDirection HitDirection)
{
	switch (HitDirection)
	{
	case Waves_EHitDirection::HD_Back: return TEXT("Back");
	case Waves_EHitDirection::HD_Left: return TEXT("Left");
	case Waves_EHitDirection::HD_Right: return TEXT("Right");
	case Waves_EHitDirection::HD_Forward: return TEXT("Forward");
	default: return TEXT("None");
	}
}

FClosestActorWithTagResult UWAV_BlueprintLibrary::FindClosestActorWithTag(const UObject* WorldContextObject, const FVector& Origin,
                                                    const FName& Tag)
{
	TArray<AActor*> ActorsWithTag;
	UGameplayStatics::GetAllActorsWithTag(WorldContextObject, Tag, ActorsWithTag);

	float ClosestDistance = TNumericLimits<float>::Max();
	AActor* ClosestActor = nullptr;

	for (AActor* Actor : ActorsWithTag)
	{
		if (!IsValid(Actor)) continue;
		auto BaseCharacter = Cast<ABaseCharacter>(Actor);
		if (!IsValid(BaseCharacter) || !BaseCharacter->IsAlive()) continue;

		const float Distance = FVector::Dist(Origin, BaseCharacter->GetActorLocation());
		if (Distance < ClosestDistance)
		{
			ClosestDistance = Distance;
			ClosestActor = Actor;
		}
	}

	FClosestActorWithTagResult Result;
	Result.Actor = ClosestActor;
	Result.Distance = ClosestDistance;

	return Result;
}
