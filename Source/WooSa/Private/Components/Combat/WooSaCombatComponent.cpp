// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/WooSaCombatComponent.h"
#include "Items/Weapons/WooSaWeapon.h"

AWooSaWeapon* UWooSaCombatComponent::GetWooSaCarriedWeaponByTag(FGameplayTag InWeaponTag) const
{
	return Cast<AWooSaWeapon>(GetCharacterCarriedWeaponByTag(InWeaponTag));
}

AWooSaWeapon* UWooSaCombatComponent::GetWooSaCurrentEquippedWeapon() const
{
	return Cast<AWooSaWeapon>(GetCharacterCurrentEquippedWeapon());
}
