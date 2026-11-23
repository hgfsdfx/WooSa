// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/PawnCombatComponent.h"
#include "Items/Weapons/WeaponBase.h"

void UPawnCombatComponent::RegisterSpawnedWeapon(FGameplayTag InWeaponTagToRegister, AWeaponBase* InWeapon)
{
    check(InWeapon);
    CharacterCarriedWaeponMap.Emplace(InWeaponTagToRegister, InWeapon);
    CurrentEquippedWeaponTag = InWeaponTagToRegister;
}

AWeaponBase* UPawnCombatComponent::GetCharacterCurrentEquippedWeapon() const
{
    return GetCharacterCarriedWeaponByTag(CurrentEquippedWeaponTag);
}

AWeaponBase* UPawnCombatComponent::GetCharacterCarriedWeaponByTag(FGameplayTag InWeaponTagToGet) const
{
	if (CharacterCarriedWaeponMap.Contains(InWeaponTagToGet))
    {
        if (AWeaponBase* const* FoundWeapon = CharacterCarriedWaeponMap.Find(InWeaponTagToGet))
        {
            return *FoundWeapon;
        }
    }

	return nullptr;
}