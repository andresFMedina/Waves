// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AttributeSet/WAV_BaseAttributeSet.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayEffectExtension.h"
#include "Utils/GameplayTags.h"

UWAV_BaseAttributeSet::UWAV_BaseAttributeSet()
{
	InitAttackPower(1.f);
	InitMoveSpeedMultiplier(1.f);
}

void UWAV_BaseAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);

	// MaxHealth changes after initialization (upgrades, buffs) move the current Health by the same amount,
	// so a +MaxHealth upgrade also heals, and a reduction never leaves Health above the new maximum.
	if (Attribute == GetMaxHealthAttribute() && OldValue > 0.f && !FMath::IsNearlyEqual(OldValue, NewValue))
	{
		const float CurrentHealth = GetHealth();
		if (CurrentHealth > 0.f)
		{
			SetHealth(FMath::Clamp(CurrentHealth + (NewValue - OldValue), 1.f, NewValue));
		}
	}
}

void UWAV_BaseAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	// Only the lower bound here: init effects may set Health before MaxHealth in the same execution.
	if (Attribute == GetHealthAttribute() || Attribute == GetMaxHealthAttribute() || Attribute == GetAttackPowerAttribute())
	{
		NewValue = FMath::Max(NewValue, 0.f);
	}
	else if (Attribute == GetMoveSpeedMultiplierAttribute())
	{
		NewValue = FMath::Max(NewValue, 0.1f);
	}
}

void UWAV_BaseAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	bool bJustDied = false;

	if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute())
	{
		const float OldHealth = GetHealth();
		const float Damage = GetIncomingDamage();
		SetIncomingDamage(0.f);
		if (Damage > 0.f && OldHealth > 0.f)
		{
			SetHealth(FMath::Max(OldHealth - Damage, 0.f));
			bJustDied = GetHealth() <= 0.f;
		}
	}
	else if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		if (GetMaxHealth() > 0.f && GetHealth() > GetMaxHealth())
		{
			SetHealth(GetMaxHealth());
		}
		// Direct Health modifiers (e.g. instant init effects) only count as death when they removed health.
		bJustDied = bAttributesInitialized && GetHealth() <= 0.f && Data.EvaluatedData.Magnitude < 0.f;
	}

	if (bJustDied)
	{
		if (AActor* Avatar = Data.Target.GetAvatarActor())
		{
			FGameplayEventData Payload;
			Payload.EventTag = WavesTags::Events::Death;
			Payload.Target = Avatar;
			Payload.Instigator = Data.EffectSpec.GetContext().GetOriginalInstigator();
			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Avatar, WavesTags::Events::Death, Payload);
		}
	}

	if (!bAttributesInitialized)
	{
		bAttributesInitialized = true;
		OnAttribInitialized.Broadcast();
	}
}
