// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/WooSaCombatComponent.h"
#include "Items/Weapons/WooSaWeapon.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Characters/EnemyCharacter.h"
#include "WooSaGameplayTags.h"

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

    const TWeakObjectPtr<AActor> TargetKey(Enemy);
    if (HitActorsThisWindow.Contains(TargetKey))
    {
        return;
    }

    HitActorsThisWindow.Add(TargetKey);

    AActor* Attacker = GetOwner();

    FGameplayEventData EventData;
    EventData.Instigator = Attacker;
    EventData.Target = Enemy;

    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Attacker, WooSaGameplayTags::Shared_Event_MeleeHit, EventData);
}