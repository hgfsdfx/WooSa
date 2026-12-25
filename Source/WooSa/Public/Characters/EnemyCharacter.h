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

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UWidgetComponent> EnemyStatusWidgetComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|TargetLock")
	TObjectPtr<UWidgetComponent> TargetLockWidgetComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI", meta = (ClampMin = "0.1"))
	float StatusWidgetDisplayTime = 4.f;

	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "WooSa|Rest")
	bool bResetOnRest = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "WooSa|Reward", meta = (ClampMin = "0"))
    int32 GoldReward = 0;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "WooSa|Reward", meta = (ClampMin = "0"))
    int32 ExperienceReward = 0;

private:
	enum class EInitState : uint8 { NotStarted, Loading, Ready };
	EInitState InitState = EInitState::NotStarted;
	TSharedPtr<FStreamableHandle> InitDataLoadHandle;

	void InitEnemyData();
	void OnEnemyInitDataLoaded();

	UPROPERTY(Transient)
	TObjectPtr<UEnemyStatusWidget> EnemyStatusWidget;

	FTimerHandle StatusWidgetTimerHandle;
	void HandleHealthChanged(const FOnAttributeChangeData& Data);
	void HandleMaxHealthChanged(const FOnAttributeChangeData& Data);
	void HandleDeceptionChanged(float CurrentDeception, float MaxDeception);
	void RefreshHealthBar();
	void ShowStatusWidget();
	void HideStatusWidget();

	FTransform InitialSpawnTransform;
	FDelegateHandle DeathTagChangedHandle;
	void HandleDeathTagChanged(FGameplayTag Tag, int32 NewCount);
	void DeactivateEnemy();

	bool bRewardGranted = false;

public:
	UFUNCTION(BlueprintPure, Category = "WooSa|Combat")
	FORCEINLINE UEnemyCombatComponent* GetEnemyCombatComponent() const { return EnemyCombatComponent;}

	UFUNCTION(BlueprintPure, Category = "WooSa|AI")
	bool IsEnemyDataReady() const;

	void ResetEnemyAtRest();

	UFUNCTION(BlueprintCallable, Category = "WooSa|TargetLock")
	void SetTargetLockMarkerVisible(bool bVisible);

	void GrantDeathReward(AActor* Attacker);
};
