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
		/** SetByCaller duration (seconds) of UWAV_CooldownEffect. */
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Cooldown)
	}
	namespace Status
	{
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Dead)
		/** Granted by the slow effect while it lasts. */
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Slowed)
	}
	/** Granted to the owner while an ability is on cooldown (UWAV_GameplayAbility::CooldownTags). */
	namespace Cooldown
	{
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(SpecialAttack)
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Definitive)
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Dodge)
	}
	namespace Events
	{
		/** Sent to the dying actor when its Health reaches 0. */
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Death)
		/** Sent to the attacker by ANS_MeleeTrace for each actor hit (Payload.Target = hit actor). */
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(MeleeHit)
		/** Sent to the caster by the ultimate montage (AN_SendGameplayEvent): UWAV_AreaBurstAbility hits the area. */
		WAVES_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(AreaBurst)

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

