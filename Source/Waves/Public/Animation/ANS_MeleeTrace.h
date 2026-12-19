// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "ANS_MeleeTrace.generated.h"

/**
 * Sphere-sweeps along a weapon/limb while active. For every hostile actor hit (once per actor per window),
 * sends HitEventTag to the animated actor with Payload.Target = the hit actor and the hit result as target data.
 * The attacking ability (UWAV_DamageAbility) listens for that event and applies the damage.
 *
 * With only StartSocket set, it sweeps from the socket's previous position to its current one.
 * With EndSocket set too, it sweeps the segment Start -> End every tick (a blade).
 */
UCLASS(meta = (DisplayName = "Melee Trace"))
class WAVES_API UANS_MeleeTrace : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	UANS_MeleeTrace();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Melee")
	FName StartSocket = TEXT("hand_r");

	/** Optional. When set, the trace covers the segment between StartSocket and EndSocket. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Melee")
	FName EndSocket = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Melee", meta = (ClampMin = "1.0"))
	float Radius = 40.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Waves|Melee")
	FGameplayTag HitEventTag;

	UPROPERTY(EditAnywhere, Category = "Waves|Melee")
	bool bDrawDebug = false;

	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	virtual FString GetNotifyName_Implementation() const override;

private:
	struct FTraceState
	{
		TSet<TWeakObjectPtr<AActor>> HitActors;
		FVector PreviousStart = FVector::ZeroVector;
	};

	void Trace(USkeletalMeshComponent* MeshComp, FTraceState& State) const;

	/** Notify state objects are shared by every mesh playing the animation, so state is kept per mesh. */
	TMap<TWeakObjectPtr<USkeletalMeshComponent>, FTraceState> ActiveTraces;
};
