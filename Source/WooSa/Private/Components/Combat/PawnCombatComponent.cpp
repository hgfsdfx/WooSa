// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/PawnCombatComponent.h"
#include "Items/Weapons/WeaponBase.h"
#include "Components/BoxComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "WooSaGameplayTags.h"

void UPawnCombatComponent::RegisterSpawnedWeapon(FGameplayTag InWeaponTagToRegister, AWeaponBase* InWeapon)
{
    if (!IsValid(InWeapon) || !InWeaponTagToRegister.IsValid())
    {
        UE_LOG(LogTemp, Warning, TEXT("Weapon registration failed: %s"), *GetNameSafe(GetOwner()));
        return;
    }

    InWeapon->OnWeaponHitTarget.BindUObject(this, &UPawnCombatComponent::OnHitTargetActor);
    CharacterCarriedWeaponMap.Add(InWeaponTagToRegister, InWeapon);
    CurrentEquippedWeaponTag = InWeaponTagToRegister;
}

AWeaponBase* UPawnCombatComponent::GetCharacterCurrentEquippedWeapon() const
{
    return GetCharacterCarriedWeaponByTag(CurrentEquippedWeaponTag);
}

AWeaponBase* UPawnCombatComponent::GetCharacterCarriedWeaponByTag(FGameplayTag InWeaponTagToGet) const
{
    AWeaponBase* Weapon = CharacterCarriedWeaponMap.FindRef(InWeaponTagToGet).Get();

    return IsValid(Weapon) ? Weapon : nullptr;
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

bool UPawnCombatComponent::TryRegisterHitTarget(AActor* Target)
{
    if (!IsValid(Target))
    {
        return false;
    }

    const TWeakObjectPtr<AActor> TargetKey(Target);

    if (HitActorsThisWindow.Contains(TargetKey))
    {
        return false;
    }

    HitActorsThisWindow.Add(TargetKey);

    return true;
}

void UPawnCombatComponent::SendMeleeHitEvent(AActor* Target) const
{
    AActor* Attacker = GetOwner();

    if (!IsValid(Attacker) || !IsValid(Target))
    {
        return;
    }

    FGameplayEventData EventData;
    EventData.Instigator = Attacker;
    EventData.Target = Target;

    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
        Attacker,
        WooSaGameplayTags::Shared_Event_MeleeHit,
        EventData);
}