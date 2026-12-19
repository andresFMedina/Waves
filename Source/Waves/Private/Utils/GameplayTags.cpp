#include "Utils/GameplayTags.h"

namespace WavesTags
{
	namespace Data
	{
		UE_DEFINE_GAMEPLAY_TAG(Damage, "WavesTags.Data.Damage")
		UE_DEFINE_GAMEPLAY_TAG(Experience, "WavesTags.Data.Experience")
		UE_DEFINE_GAMEPLAY_TAG(Cooldown, "WavesTags.Data.Cooldown")
	}
	namespace Status
	{
		UE_DEFINE_GAMEPLAY_TAG(Dead, "WavesTags.Status.Dead")
		UE_DEFINE_GAMEPLAY_TAG(Slowed, "WavesTags.Status.Slowed")
	}
	namespace Cooldown
	{
		UE_DEFINE_GAMEPLAY_TAG(SpecialAttack, "WavesTags.Cooldown.SpecialAttack")
		UE_DEFINE_GAMEPLAY_TAG(Definitive, "WavesTags.Cooldown.Definitive")
		UE_DEFINE_GAMEPLAY_TAG(Dodge, "WavesTags.Cooldown.Dodge")
	}
	namespace Events
	{
		UE_DEFINE_GAMEPLAY_TAG(Death, "WavesTags.Events.Death")
		UE_DEFINE_GAMEPLAY_TAG(MeleeHit, "WavesTags.Events.MeleeHit")
		UE_DEFINE_GAMEPLAY_TAG(AreaBurst, "WavesTags.Events.AreaBurst")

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