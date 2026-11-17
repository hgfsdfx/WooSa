// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/PawnCombatComponent.h"
#include "Items/Weapons/WeaponBase.h"

void UPawnCombatComponent::RegisterSpawnedWeapon(AWeaponBase* InWeapon)
{
    EquippedWeapon = InWeapon;
}

AWeaponBase* UPawnCombatComponent::GetCharacterCurrentEquippedWeapon() const
{
    return EquippedWeapon.Get();
}