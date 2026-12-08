// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/WooSaDamageExecution.h"
#include "AbilitySystem/WooSaAttributeSet.h"
#include "WooSaGameplayTags.h"

UWooSaDamageExecution::UWooSaDamageExecution() : AttackPowerCapture(UWooSaAttributeSet::GetAttackPowerAttribute(), EGameplayEffectAttributeCaptureSource::Source, false), DefensePowerCapture(UWooSaAttributeSet::GetDefensePowerAttribute(), EGameplayEffectAttributeCaptureSource::Target, false)
{
    RelevantAttributesToCapture.Add(AttackPowerCapture);
    RelevantAttributesToCapture.Add(DefensePowerCapture);
}

void UWooSaDamageExecution::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams, FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
    const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();

    FAggregatorEvaluateParameters EvalParams;
    EvalParams.SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
    EvalParams.TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

    float BaseAttackPower = 0.f;
    float DefensePower = 0.f;

    if (!ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(AttackPowerCapture, EvalParams, BaseAttackPower) ||
        !ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DefensePowerCapture, EvalParams, DefensePower))
    {
        return;
    }

    const float AdditionalDamage = Spec.GetSetByCallerMagnitude(WooSaGameplayTags::SetByCaller_AdditionalDamage, false, 1.f);

    const float EffectiveDefense = DefensePower;
    const float FinalDamage = BaseAttackPower * AdditionalDamage / EffectiveDefense;

    if (FinalDamage > 0.f)
    {
        OutExecutionOutput.AddOutputModifier(
            FGameplayModifierEvaluatedData(
                UWooSaAttributeSet::GetDamageTakenAttribute(),
                EGameplayModOp::Override,
                FinalDamage));
    }
}
