// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/EnemyStatusWidget.h"
#include "Components/ProgressBar.h"

void UEnemyStatusWidget::UpdateHealth(float CurrentHealth, float MaxHealth)
{
    if (!HealthBar)
    {
        return;
    }

    const float HealthPercent = MaxHealth > 0.f ? FMath::Clamp(CurrentHealth / MaxHealth, 0.f, 1.f) : 0.f;

    HealthBar->SetPercent(HealthPercent);
}

void UEnemyStatusWidget::UpdateDeception(float CurrentDeception, float MaxDeception)
{
    if (!DeceptionBar)
    {
        return;
    }

    const float DeceptionPercent = MaxDeception > 0.f ? FMath::Clamp(CurrentDeception / MaxDeception, 0.f, 1.f) : 0.f;

    DeceptionBar->SetPercent(DeceptionPercent);
}