// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/CharacterInit/DataAsset_WooSaInitData.h"
#include "AbilitySystem/Abilities/WooSaGameplayAbility.h"
#include "AbilitySystem/WooSaAbilitySystemComponent.h"

void UDataAsset_WooSaInitData::GiveToAbilitySystemComponent(UWooSaAbilitySystemComponent* InASCToGive, int32 ApplyLevel)
{
    Super::GiveToAbilitySystemComponent(InASCToGive, ApplyLevel);

    for (const FWooSaAbilitySet& AbilitySet : WooSaAbilitySets)
    {
        if(!AbilitySet.IsValid()) continue;

        FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);
        AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();
        AbilitySpec.Level = ApplyLevel;
        AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilitySet.InputTag);

        InASCToGive->GiveAbility(AbilitySpec);
    }
}