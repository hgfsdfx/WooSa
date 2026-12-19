// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystem/WooSaAbilitySystemComponent.h"
#include "WooSaAttributeSet.generated.h"

/**
 * 
 */
UCLASS()
class WOOSA_API UWooSaAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
	UWooSaAttributeSet();

	UPROPERTY(BlueprintReadOnly, Category = "Health")
	FGameplayAttributeData CurrentHealth;
	ATTRIBUTE_ACCESSORS_BASIC(UWooSaAttributeSet,CurrentHealth)

	UPROPERTY(BlueprintReadOnly, Category = "Health")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS_BASIC(UWooSaAttributeSet,MaxHealth)

	UPROPERTY(BlueprintReadOnly, Category = "Talismans")
	FGameplayAttributeData CurrentTalismans;
	ATTRIBUTE_ACCESSORS_BASIC(UWooSaAttributeSet,CurrentTalismans)

	UPROPERTY(BlueprintReadOnly, Category = "Talismans")
	FGameplayAttributeData MaxTalismans;
	ATTRIBUTE_ACCESSORS_BASIC(UWooSaAttributeSet,MaxTalismans)

	UPROPERTY(BlueprintReadOnly, Category = "Potion")
	FGameplayAttributeData CurrentPotion;
	ATTRIBUTE_ACCESSORS_BASIC(UWooSaAttributeSet,CurrentPotion)

	UPROPERTY(BlueprintReadOnly, Category = "Potion")
	FGameplayAttributeData MaxPotion;
	ATTRIBUTE_ACCESSORS_BASIC(UWooSaAttributeSet,MaxPotion)

	UPROPERTY(BlueprintReadOnly, Category = "Damage")
	FGameplayAttributeData AttackPower;
	ATTRIBUTE_ACCESSORS_BASIC(UWooSaAttributeSet,AttackPower)

	UPROPERTY(BlueprintReadOnly, Category = "Damage")
	FGameplayAttributeData DefensePower;
	ATTRIBUTE_ACCESSORS_BASIC(UWooSaAttributeSet,DefensePower)

	UPROPERTY(BlueprintReadOnly, Category = "Damage")
	FGameplayAttributeData DamageTaken;
	ATTRIBUTE_ACCESSORS_BASIC(UWooSaAttributeSet, DamageTaken)

	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
};