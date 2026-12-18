#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace WavesTags
{	
	namespace Events
	{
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

