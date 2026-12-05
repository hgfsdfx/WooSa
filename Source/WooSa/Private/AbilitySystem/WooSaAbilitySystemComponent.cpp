// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/WooSaAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/WooSaGameplayAbility.h"
#include "WooSaGameplayTags.h"

void UWooSaAbilitySystemComponent::OnAbilityInputPressed(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid())
	{
		return;
	}

	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if(!AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InInputTag)) continue;

		TryActivateAbility(AbilitySpec.Handle);
	}
}

void UWooSaAbilitySystemComponent::OnAbilityInputReleased(const FGameplayTag& InInputTag)
{
}

void UWooSaAbilitySystemComponent::GrantWooSaWeaponAbilities(const TArray<FWooSaAbilitySet>& InDefaultWeaponAbilities, const TArray<FWooSaSkillAbilitySet>& inSkillWeaponAbilities, TArray<FGameplayAbilitySpecHandle>& OutGrantedAbilitySpecHandles)
{
    for (const FWooSaAbilitySet& AbilitySet : InDefaultWeaponAbilities)
    {
        if (!AbilitySet.IsValid()) continue;

        FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
        AbilitySpec.SourceObject = GetAvatarActor();
        AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilitySet.InputTag);

        OutGrantedAbilitySpecHandles.AddUnique(GiveAbility(AbilitySpec));
    }

    for (const FWooSaSkillAbilitySet& AbilitySet : inSkillWeaponAbilities)
    {
        if (!AbilitySet.IsValid()) continue;

        FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
        AbilitySpec.SourceObject = GetAvatarActor();
        AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilitySet.InputTag);

        OutGrantedAbilitySpecHandles.AddUnique(GiveAbility(AbilitySpec));
    }
}