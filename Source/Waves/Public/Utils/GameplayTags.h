#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace WavesTags
{
	namespace Events
	{
		namespace Enemy
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(EndAttack)
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact)
		}
	}
	namespace WavesAbilities
	{
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActivateOnGiven)
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(BasicAttack)
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(SpecialAttack)
		UE_DECLARE_GAMEPLAY_TAG_EXTERN(Definitive)

		namespace Enemy
		{
			UE_DECLARE_GAMEPLAY_TAG_EXTERN(Attack)
		}
	}
}

