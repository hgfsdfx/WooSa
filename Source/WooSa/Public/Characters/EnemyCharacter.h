// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/BaseCharacter.h"
#include "EnemyCharacter.generated.h"

class UEnemyCombatComponent;
class UWidgetComponent;
class UEnemyStatusWidget;
struct FOnAttributeChangeData;
struct FStreamableHandle;

/**
 * 
 */
UCLASS()
class WOOSA_API AEnemyCharacter : public ABaseCharacter
{
	GENERATED_BODY()
	
public:
	AEnemyCharacter();

protected:
	virtual void PossessedBy(AController* NewController) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	UEnemyCombatComponent* EnemyCombatComponent;

	// 적 상태 UI 컴포넌트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UWidgetComponent> EnemyStatusWidgetComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|TargetLock")
	TObjectPtr<UWidgetComponent> TargetLockWidgetComponent;

	// 마지막 피격 이후 UI 표시 시간
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI", meta = (ClampMin = "0.1"))
	float StatusWidgetDisplayTime = 4.f;

	// 휴식 시 초기화 대상 여부
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "WooSa|Rest")
	bool bResetOnRest = true;

private:
	enum class EInitState : uint8 { NotStarted, Loading, Ready };
	EInitState InitState = EInitState::NotStarted;
	TSharedPtr<FStreamableHandle> InitDataLoadHandle;

	void InitEnemyData();
	void OnEnemyInitDataLoaded();

	// 적 상태 위젯 참조
	UPROPERTY(Transient)
	TObjectPtr<UEnemyStatusWidget> EnemyStatusWidget;
	// UI 숨김 타이머
	FTimerHandle StatusWidgetTimerHandle;
	// 체력 변경 감지
	void HandleHealthChanged(const FOnAttributeChangeData& Data);
	// 최대 체력 변경 감지
	void HandleMaxHealthChanged(const FOnAttributeChangeData& Data);
	// 기만 게이지 변경 감지
	void HandleDeceptionChanged(float CurrentDeception, float MaxDeception);
	// 체력바 갱신
	void RefreshHealthBar();
	// UI 표시
	void ShowStatusWidget();
	// UI 숨김
	void HideStatusWidget();

	// 최초 배치 위치 및 회전
	FTransform InitialSpawnTransform;
	// 사망 태그 변경 감지 핸들
	FDelegateHandle DeathTagChangedHandle;
	// 사망 태그 변경 감지
	void HandleDeathTagChanged(FGameplayTag Tag, int32 NewCount);
	// 몬스터 비활성화
	void DeactivateEnemy();

public:
	UFUNCTION(BlueprintPure, Category = "WooSa|Combat")
	FORCEINLINE UEnemyCombatComponent* GetEnemyCombatComponent() const { return EnemyCombatComponent;}

	UFUNCTION(BlueprintPure, Category = "WooSa|AI")
	bool IsEnemyDataReady() const;

	// 휴식 시 몬스터 초기화
	void ResetEnemyAtRest();

	UFUNCTION(BlueprintCallable, Category = "WooSa|TargetLock")
	void SetTargetLockMarkerVisible(bool bVisible);
};
