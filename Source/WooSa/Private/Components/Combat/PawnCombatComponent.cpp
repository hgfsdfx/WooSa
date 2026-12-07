// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/PawnCombatComponent.h"
#include "Items/Weapons/WeaponBase.h"
#include "Components/BoxComponent.h"

void UPawnCombatComponent::RegisterSpawnedWeapon(FGameplayTag InWeaponTagToRegister, AWeaponBase* InWeapon)
{
    check(InWeapon);
    InWeapon->OnWeaponHitTarget.BindUObject(this, &UPawnCombatComponent::OnHitTargetActor);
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

void UPawnCombatComponent::ToggleWeaponCollision(bool bEnable)
{
    if (!bEnable)
    {
        HitActorsThisWindow.Reset();
    }

    AWeaponBase* Weapon = GetCharacterCurrentEquippedWeapon();
    if (!IsValid(Weapon))
    {
        return;
    }

    UBoxComponent* CollisionBox = Weapon->GetWeaponCollisionBox();
    if (IsValid(CollisionBox))
    {
        CollisionBox->SetCollisionEnabled(bEnable ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
    }
}

void UPawnCombatComponent::OnHitTargetActor(AActor* HitActor)
{
    // 실제 적중 처리는 플레이어와 적의 전투 컴포넌트에서 구현한다.
}