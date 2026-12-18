#include "Utils/GameplayTags.h"

namespace WavesTags
{
	namespace Events
	{
		namespace Enemy
		{
			UE_DEFINE_GAMEPLAY_TAG(EndAttack, "WavesTags.Events.Enemy.EndAttack")			
			UE_DEFINE_GAMEPLAY_TAG(HitReact, "WavesTags.Events.Enemy.HitReact")			
		}
	}
	namespace WavesAbilities
	{
		UE_DEFINE_GAMEPLAY_TAG(ActivateOnGiven, "WavesTags.WavesAbilities.ActivateOnGiven")
		UE_DEFINE_GAMEPLAY_TAG(BasicAttack, "WavesTags.WavesAbilities.BasicAttack")
		UE_DEFINE_GAMEPLAY_TAG(SpecialAttack, "WavesTags.WavesAbilities.SpecialAttack")
		UE_DEFINE_GAMEPLAY_TAG(Definitive, "WavesTags.WavesAbilities.Definitive")
		UE_DEFINE_GAMEPLAY_TAG(Dodge, "WavesTags.WavesAbilities.Dodge")

		namespace Enemy
		{
			UE_DEFINE_GAMEPLAY_TAG(Attack, "WavesTags.WavesAbilities.Enemy.Attack")			
		}
		
	}
}