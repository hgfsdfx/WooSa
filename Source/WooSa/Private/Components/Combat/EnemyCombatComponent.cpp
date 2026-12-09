// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/EnemyCombatComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Characters/WooSaCharacter.h"
#include "WooSaGameplayTags.h"

void UEnemyCombatComponent::OnHitTargetActor(AActor* HitActor)
{
    AWooSaCharacter* Player = Cast<AWooSaCharacter>(HitActor);
    if (!IsValid(Player) || !Player->IsPlayerControlled())
    {
        return;
    }

    const TWeakObjectPtr<AActor> TargetKey(Player);
    if (HitActorsThisWindow.Contains(TargetKey))
    {
        return;
    }

    HitActorsThisWindow.Add(TargetKey);

    AActor* Attacker = GetOwner();

    FGameplayEventData EventData;
    EventData.Instigator = Attacker;
    EventData.Target = Player;

    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
        Attacker,
        WooSaGameplayTags::Shared_Event_MeleeHit,
        EventData);
}
