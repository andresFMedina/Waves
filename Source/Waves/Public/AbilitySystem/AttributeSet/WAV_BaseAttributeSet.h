// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "WAV_BaseAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FAttributesInitialized);

UCLASS()
class WAVES_API UWAV_BaseAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UWAV_BaseAttributeSet();

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;

	UPROPERTY(BlueprintAssignable)
	FAttributesInitialized OnAttribInitialized;

	bool bAttributesInitialized = false;

	UPROPERTY(BlueprintReadOnly, Category="Waves|Attributes")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(ThisClass, Health)

	UPROPERTY(BlueprintReadOnly, Category="Waves|Attributes")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(ThisClass, MaxHealth)

	/** Multiplier applied to every base damage this character deals (1 = unmodified). */
	UPROPERTY(BlueprintReadOnly, Category="Waves|Attributes")
	FGameplayAttributeData AttackPower;
	ATTRIBUTE_ACCESSORS(ThisClass, AttackPower)

	/** Multiplier of the character's base MaxWalkSpeed (1 = unmodified). Upgrades add to it, slows reduce it. */
	UPROPERTY(BlueprintReadOnly, Category="Waves|Attributes")
	FGameplayAttributeData MoveSpeedMultiplier;
	ATTRIBUTE_ACCESSORS(ThisClass, MoveSpeedMultiplier)

	/** Meta attribute: damage received this execution. Converted into Health loss and reset to 0. */
	UPROPERTY(BlueprintReadOnly, Category="Waves|Attributes|Meta")
	FGameplayAttributeData IncomingDamage;
	ATTRIBUTE_ACCESSORS(ThisClass, IncomingDamage)
};
