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

    ABILITYLIST_SCOPE_LOCK();

    for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
    {
        if (!AbilitySpec.GetDynamicSpecSourceTags().HasTagExact(InInputTag))
        {
            continue;
        }

        TryActivateAbility(AbilitySpec.Handle);
    }
}

void UWooSaAbilitySystemComponent::OnAbilityInputReleased(const FGameplayTag& InInputTag)
{
}

void UWooSaAbilitySystemComponent::GrantWooSaWeaponAbilities(const TArray<FWooSaAbilitySet>& InDefaultWeaponAbilities, const TArray<FWooSaSkillAbilitySet>& InSkillWeaponAbilities)
{
    for (const FWooSaAbilitySet& AbilitySet : InDefaultWeaponAbilities)
    {
        GrantWeaponAbility(AbilitySet);
    }

    for (const FWooSaSkillAbilitySet& AbilitySet : InSkillWeaponAbilities)
    {
        GrantWeaponAbility(AbilitySet);
    }
}

void UWooSaAbilitySystemComponent::GrantWeaponAbility(const FWooSaAbilitySet& AbilitySet)
{
    if (!AbilitySet.IsValid())
    {
        return;
    }

    FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
    AbilitySpec.SourceObject = GetAvatarActor();
    AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilitySet.InputTag);

    GiveAbility(AbilitySpec);
}