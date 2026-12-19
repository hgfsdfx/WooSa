// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/EnemyCombatComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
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

void UEnemyCombatComponent::ResetDeceptionAtRest()
{
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(DeceptionTimerHandle);
    }

    ResetDeception();
}

void UEnemyCombatComponent::OnHitTargetActor(AActor* HitActor)
{
    ABaseCharacter* Target = Cast<ABaseCharacter>(HitActor);
    if (!IsValid(Target))
    {
        return;
    }

    UAbilitySystemComponent* TargetASC = Target->GetAbilitySystemComponent();
    if (!TargetASC || TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Dead))
    {
        return;
    }

    const bool bIsPlayer = Target->IsPlayerControlled();
    const bool bIsPlayerSummon = TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Player_Summon);

    if (!bIsPlayer && !bIsPlayerSummon)
    {
        return;
    }

    if (!TryRegisterHitTarget(Target))
    {
        return;
    }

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

    SendMeleeHitEvent(Target);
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

    if (EnemyASC && EnemyASC->HasMatchingGameplayTag(WooSaGameplayTags::Enemy_Status_Deceived))
    {
        EnemyASC->RemoveLooseGameplayTag(WooSaGameplayTags::Enemy_Status_Deceived);
    }
}