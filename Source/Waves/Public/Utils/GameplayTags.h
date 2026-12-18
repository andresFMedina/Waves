#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace WavesTags
{
	namespace Data
	{
		/** SetByCaller magnitude used by the damage effect. */
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage)
		/** SetByCaller magnitude used by the experience effect. */
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Experience)
	}
	namespace Status
	{
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Dead)
	}
	namespace Events
	{
		/** Sent to the dying actor when its Health reaches 0. */
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Death)
		/** Sent to the attacker by ANS_MeleeTrace for each actor hit (Payload.Target = hit actor). */
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(MeleeHit)

		namespace Enemy
		{
			WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(EndAttack)
			WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact)
		}
	}
	namespace WavesAbilities
	{
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActivateOnGiven)
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(BasicAttack)
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(SpecialAttack)
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Definitive)
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Dodge)

		namespace Enemy
		{
			WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attack)
		}
	}
}

