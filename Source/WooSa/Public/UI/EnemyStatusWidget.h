// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "EnemyStatusWidget.generated.h"

class UProgressBar;

/**
 * 
 */
UCLASS()
class WOOSA_API UEnemyStatusWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
    // 적 체력바 갱신
    void UpdateHealth(float CurrentHealth, float MaxHealth);

    // 적 기만 게이지 갱신
    void UpdateDeception(float CurrentDeception, float MaxDeception);

protected:
    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> HealthBar;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> DeceptionBar;
};
