// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/WAV_AbilitySystemComponent.h"

#include "Utils/GameplayTags.h"


void UWAV_AbilitySystemComponent::OnGiveAbility(FGameplayAbilitySpec& AbilitySpec)
{
	Super::OnGiveAbility(AbilitySpec);
	HandleAutoActivatedAbility(AbilitySpec);
}

void UWAV_AbilitySystemComponent::SetAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level)
{
	if (!GetAvatarActor()) return;

	if (const auto AbilitySpec = FindAbilitySpecFromClass(AbilityClass))
	{
		AbilitySpec->Level = Level;
		MarkAbilitySpecDirty(*AbilitySpec);
	}
}

void UWAV_AbilitySystemComponent::AddToAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level)
{
	if (!GetAvatarActor()) return;

	if (const auto AbilitySpec = FindAbilitySpecFromClass(AbilityClass))
	{
		AbilitySpec->Level += Level;
		MarkAbilitySpecDirty(*AbilitySpec);
	}
}

void UWAV_AbilitySystemComponent::HandleAutoActivatedAbility(const FGameplayAbilitySpec& AbilitySpec)
{
	if (AbilitySpec.Ability)
	{
		for (const auto& Tag : AbilitySpec.Ability->GetAssetTags())
		{
			if (Tag.MatchesTagExact(WavesTags::WavesAbilities::ActivateOnGiven))
			{
				TryActivateAbility(AbilitySpec.Handle);
			}
		}
	}

	
}
