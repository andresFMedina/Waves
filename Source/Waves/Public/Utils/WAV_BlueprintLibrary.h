// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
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
};
