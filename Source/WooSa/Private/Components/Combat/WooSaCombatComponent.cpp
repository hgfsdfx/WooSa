// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/WooSaCombatComponent.h"
#include "Items/Weapons/WooSaWeapon.h"
#include "Characters/EnemyCharacter.h"
#include "WooSaGameplayTags.h"
#include "AbilitySystemComponent.h"

AWooSaWeapon* UWooSaCombatComponent::GetWooSaCarriedWeaponByTag(FGameplayTag InWeaponTag) const
{
	return Cast<AWooSaWeapon>(GetCharacterCarriedWeaponByTag(InWeaponTag));
}

AWooSaWeapon* UWooSaCombatComponent::GetWooSaCurrentEquippedWeapon() const
{
	return Cast<AWooSaWeapon>(GetCharacterCurrentEquippedWeapon());
}

void UWooSaCombatComponent::OnHitTargetActor(AActor* HitActor)
{
    AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(HitActor);
    if (!IsValid(Enemy))
    {
        return;
    }

    UAbilitySystemComponent* TargetASC = Enemy->GetAbilitySystemComponent();
    if (!TargetASC || TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Dead))
    {
        return;
    }

    if (!TryRegisterHitTarget(Enemy))
    {
        return;
    }

    SendMeleeHitEvent(Enemy);
}