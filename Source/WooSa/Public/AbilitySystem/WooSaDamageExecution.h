// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "WooSaDamageExecution.generated.h"

/**
 * 
 */
UCLASS()
class WOOSA_API UWooSaDamageExecution : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()
	
public:
    UWooSaDamageExecution();

    virtual void Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;

private:
    FGameplayEffectAttributeCaptureDefinition AttackPowerCapture;
    FGameplayEffectAttributeCaptureDefinition DefensePowerCapture;
};
