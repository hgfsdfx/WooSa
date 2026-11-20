// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/WooSaAbilitySystemComponent.h"

void UWooSaAbilitySystemComponent::OnAbilityInputPressed(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid())
	{
		return;
	}

	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if(!AbilitySpec.DynamicAbilityTags.HasTagExact(InInputTag)) continue;

		TryActivateAbility(AbilitySpec.Handle);
	}
}

void UWooSaAbilitySystemComponent::OnAbilityInputReleased(const FGameplayTag& InInputTag)
{
}