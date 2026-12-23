// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Combat/PawnCombatComponent.h"
#include "EnemyCombatComponent.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnDeceptionChanged, float, float);

/**
 * 
 */
UCLASS()
class WOOSA_API UEnemyCombatComponent : public UPawnCombatComponent
{
	GENERATED_BODY()

public:
    // 기만 게이지 변경 시 호출
    FOnDeceptionChanged OnDeceptionChanged;

    // 기만 게이지 증가
    UFUNCTION(BlueprintCallable, Category = "WooSa|Deception")
    void AddDeception(float Amount);

    // 현재 기만 게이지 반환
    UFUNCTION(BlueprintPure, Category = "WooSa|Deception")
    float GetCurrentDeception() const { return CurrentDeception; }

    // 최대 기만 게이지 반환
    UFUNCTION(BlueprintPure, Category = "WooSa|Deception")
    float GetMaxDeception() const { return MaxDeception; }

    // 휴식 시 기만 상태 및 타이머 초기화
    void ResetDeceptionAtRest();

    void RegisterPerfectDodge() {AddDeception(PerfectDodgeDeception);}

protected:
    virtual void OnHitTargetActor(AActor* HitActor) override;

    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    // 최대 기만 게이지
    UPROPERTY(EditDefaultsOnly, Category = "WooSa|Deception", meta = (ClampMin = "1.0"))
    float MaxDeception = 100.f;

    // 기만 상태 지속시간
    UPROPERTY(EditDefaultsOnly, Category = "WooSa|Deception", meta = (ClampMin = "0.01"))
    float DeceptionDuration = 10.f;

    // 완벽한 회피 성공 시 기만 증가량
    UPROPERTY(EditDefaultsOnly, Category = "WooSa|Deception", meta = (ClampMin = "0.0"))
    float PerfectDodgeDeception = 20.f;

private:
    // 현재 기만 게이지
    UPROPERTY(VisibleInstanceOnly, Category = "WooSa|Deception")
    float CurrentDeception = 0.f;

    // 기만 상태 종료 타이머
    FTimerHandle DeceptionTimerHandle;

    // 기만 상태 종료 및 게이지 초기화
    void ResetDeception();
};
