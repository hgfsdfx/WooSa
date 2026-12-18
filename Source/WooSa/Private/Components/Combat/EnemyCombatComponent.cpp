// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/EnemyCombatComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Characters/WooSaCharacter.h"
#include "WooSaGameplayTags.h"
#include "AbilitySystemComponent.h"
#include "Characters/BaseCharacter.h"
#include "TimerManager.h"
#include "Engine/World.h"

void UEnemyCombatComponent::AddDeception(float Amount)
{
    AActor* Enemy = GetOwner();

    if (!IsValid(Enemy) || !Enemy->HasAuthority() || Amount <= 0.f)
    {
        return;
    }

    UAbilitySystemComponent* EnemyASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Enemy);

    if (!EnemyASC)
    {
        return;
    }

    // 사망한 적과 이미 기만 상태인 적은 제외
    if (EnemyASC->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Dead) || EnemyASC->HasMatchingGameplayTag(WooSaGameplayTags::Enemy_Status_Deceived))
    {
        return;
    }

    // 기만 게이지 증가
    CurrentDeception = FMath::Clamp(CurrentDeception + Amount, 0.f, MaxDeception);
    // UI 갱신 알림
    OnDeceptionChanged.Broadcast(CurrentDeception,MaxDeception);

    // 테스트용 로그
    UE_LOG(LogTemp, Log,TEXT("%s Deception: %.1f / %.1f"),
        *Enemy->GetName(),
        CurrentDeception,
        MaxDeception);

    if (CurrentDeception < MaxDeception)
    {
        return;
    }

    // 기만 상태 부여
    EnemyASC->AddLooseGameplayTag(WooSaGameplayTags::Enemy_Status_Deceived);

    // 지정된 시간 이후 기만 상태 초기화
    GetWorld()->GetTimerManager().SetTimer(
        DeceptionTimerHandle,
        this,
        &UEnemyCombatComponent::ResetDeception,
        DeceptionDuration,
        false);
}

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
        // 플레이어가 완벽한 회피에 성공한 경우
        if (bIsPlayer && TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Player_Status_PerfectDodge))
        {
            AddDeception(PerfectDodgeDeception);
        }
        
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

void UEnemyCombatComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(DeceptionTimerHandle);
    }

    Super::EndPlay(EndPlayReason);
}

void UEnemyCombatComponent::ResetDeception()
{
    CurrentDeception = 0.f;

    OnDeceptionChanged.Broadcast(CurrentDeception, MaxDeception);
    UAbilitySystemComponent* EnemyASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner());

    if (EnemyASC)
    {
        EnemyASC->RemoveLooseGameplayTag(WooSaGameplayTags::Enemy_Status_Deceived);
    }

    UE_LOG(LogTemp, Log, TEXT("Deception Reset"));
}