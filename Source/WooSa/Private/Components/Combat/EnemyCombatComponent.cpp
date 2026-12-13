// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/EnemyCombatComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Characters/WooSaCharacter.h"
#include "WooSaGameplayTags.h"
#include "AbilitySystemComponent.h"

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

    // 무적 중에 닿은 이번 휘두르기는 회피한 것으로 처리한다.
    const UAbilitySystemComponent* TargetASC = Player->GetAbilitySystemComponent();
    if (TargetASC && TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Invincible))
    {
        return;
    }

    AActor* Attacker = GetOwner();

    FGameplayEventData EventData;
    EventData.Instigator = Attacker;
    EventData.Target = Player;

    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
        Attacker,
        WooSaGameplayTags::Shared_Event_MeleeHit,
        EventData);
}
