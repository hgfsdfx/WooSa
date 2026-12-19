// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "WooSaTypes/WooSaStructTypes.h"
#include "WooSaAbilitySystemComponent.generated.h"

/**
 * 
 */
UCLASS()
class WOOSA_API UWooSaAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	void OnAbilityInputPressed(const FGameplayTag& InInputTag);
	void OnAbilityInputReleased(const FGameplayTag& InInputTag);

	UFUNCTION(BlueprintCallable, Category = "WooSa|Ability")
	void GrantWooSaWeaponAbilities(const TArray<FWooSaAbilitySet>& InDefaultWeaponAbilities, const TArray<FWooSaSkillAbilitySet>& InSkillWeaponAbilities);

private:
    void GrantWeaponAbility(const FWooSaAbilitySet& AbilitySet);
};
