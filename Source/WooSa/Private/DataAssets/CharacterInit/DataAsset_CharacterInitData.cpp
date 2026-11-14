// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/CharacterInit/DataAsset_CharacterInitData.h"
#include "AbilitySystem/WooSaAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/WooSaGameplayAbility.h"

void UDataAsset_CharacterInitData::GiveToAbilitySystemComponent(UWooSaAbilitySystemComponent* InASCToGive, int32 ApplyLevel)
{
	check(InASCToGive);

	GrantAbilities(ActivateOnGivenAbilities,InASCToGive,ApplyLevel);
	GrantAbilities(ReactiveAbilities,InASCToGive,ApplyLevel); 
}

void UDataAsset_CharacterInitData::GrantAbilities(const TArray<TSubclassOf<UWooSaGameplayAbility>>& InAbilitiesToGive, UWooSaAbilitySystemComponent* InASCToGive, int32 ApplyLevel)
{
	if (InAbilitiesToGive.IsEmpty())
	{
		return;
	}

	for (const TSubclassOf<UWooSaGameplayAbility>& Ability : InAbilitiesToGive)
	{
		if(!Ability) continue;

		FGameplayAbilitySpec AbilitySpec(Ability);
		AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();
		AbilitySpec.Level = ApplyLevel;

		InASCToGive->GiveAbility(AbilitySpec);
	}
}
