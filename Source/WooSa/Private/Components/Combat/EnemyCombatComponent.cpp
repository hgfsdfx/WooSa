// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/EnemyCombatComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Characters/WooSaCharacter.h"
#include "WooSaGameplayTags.h"
#include "AbilitySystemComponent.h"
#include "Characters/BaseCharacter.h"

void UEnemyCombatComponent::OnHitTargetActor(AActor* HitActor)
{
    ABaseCharacter* Target = Cast<ABaseCharacter>(HitActor);
    if (!IsValid(Target))
    {
        return;
    }

    UAbilitySystemComponent* TargetASC = Target->GetAbilitySystemComponent();
    if (!TargetASC)
    {
        return;
    }

    // 플레이어 또는 플레이어의 소환물인지 확인
    const bool bIsPlayer = Target->IsPlayerControlled();
    const bool bIsPlayerSummon = TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Player_Summon);
    if (!bIsPlayer && !bIsPlayerSummon)
    {
        return;
    }

    // 동일한 공격 구간에서 중복 피격 방지
    const TWeakObjectPtr<AActor> TargetKey(Target);
    if (HitActorsThisWindow.Contains(TargetKey))
    {
        return;
    }
    HitActorsThisWindow.Add(TargetKey);

    // 무적 상태 확인
    if (TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Invincible))
    {
        return;
    }

    AActor* Attacker = GetOwner();

    FGameplayEventData EventData;
    EventData.Instigator = Attacker;
    EventData.Target = Target;

    UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
        Attacker,
        WooSaGameplayTags::Shared_Event_MeleeHit,
        EventData);
}
