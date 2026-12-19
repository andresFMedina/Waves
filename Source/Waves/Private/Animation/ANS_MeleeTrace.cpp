// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/ANS_MeleeTrace.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Utils/GameplayTags.h"
#include "Utils/WAV_BlueprintLibrary.h"

UANS_MeleeTrace::UANS_MeleeTrace()
{
	HitEventTag = WavesTags::Events::MeleeHit;
}

void UANS_MeleeTrace::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	if (!MeshComp) return;

	FTraceState& State = ActiveTraces.FindOrAdd(MeshComp);
	State.HitActors.Reset();
	State.PreviousStart = MeshComp->GetSocketLocation(StartSocket);

	Trace(MeshComp, State);
}

void UANS_MeleeTrace::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
	if (!MeshComp) return;

	if (FTraceState* State = ActiveTraces.Find(MeshComp))
	{
		Trace(MeshComp, *State);
	}
}

void UANS_MeleeTrace::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	ActiveTraces.Remove(MeshComp);
	// Drop entries of meshes destroyed mid-window.
	for (auto It = ActiveTraces.CreateIterator(); It; ++It)
	{
		if (!It.Key().IsValid()) It.RemoveCurrent();
	}
}

FString UANS_MeleeTrace::GetNotifyName_Implementation() const
{
	return FString::Printf(TEXT("Melee Trace (%s)"), *StartSocket.ToString());
}

void UANS_MeleeTrace::Trace(USkeletalMeshComponent* MeshComp, FTraceState& State) const
{
	UWorld* World = MeshComp->GetWorld();
	AActor* Owner = MeshComp->GetOwner();
	if (!World || !Owner) return;

	const FVector CurrentStart = MeshComp->GetSocketLocation(StartSocket);
	const FVector SweepStart = EndSocket.IsNone() ? State.PreviousStart : CurrentStart;
	const FVector SweepEnd = EndSocket.IsNone() ? CurrentStart : MeshComp->GetSocketLocation(EndSocket);
	State.PreviousStart = CurrentStart;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(MeleeTrace), false, Owner);
	TArray<FHitResult> Hits;
	World->SweepMultiByObjectType(Hits, SweepStart, SweepEnd, FQuat::Identity, FCollisionObjectQueryParams(ECC_Pawn), FCollisionShape::MakeSphere(Radius), Params);

#if ENABLE_DRAW_DEBUG
	if (bDrawDebug)
	{
		DrawDebugCapsule(World, (SweepStart + SweepEnd) * 0.5f, (SweepEnd - SweepStart).Size() * 0.5f + Radius, Radius,
			FRotationMatrix::MakeFromZ(SweepEnd - SweepStart).ToQuat(), Hits.Num() > 0 ? FColor::Red : FColor::Green, false, 1.f);
	}
#endif

	for (const FHitResult& Hit : Hits)
	{
		AActor* HitActor = Hit.GetActor();
		if (!HitActor || State.HitActors.Contains(HitActor) || !UWAV_BlueprintLibrary::AreHostile(Owner, HitActor)) continue;

		State.HitActors.Add(HitActor);

		FGameplayEventData Payload;
		Payload.EventTag = HitEventTag;
		Payload.Instigator = Owner;
		Payload.Target = HitActor;
		Payload.TargetData = UAbilitySystemBlueprintLibrary::AbilityTargetDataFromHitResult(Hit);
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Owner, HitEventTag, Payload);
	}
}
