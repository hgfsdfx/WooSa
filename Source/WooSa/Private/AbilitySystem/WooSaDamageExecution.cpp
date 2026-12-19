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

    const float EffectiveDefense = FMath::Max(DefensePower, 1.f);
    float FinalDamage = BaseAttackPower * AdditionalDamage / EffectiveDefense;

    // 피격 대상이 기만 상태일 경우 받는 피해량 10% 증가
    if (EvalParams.TargetTags && EvalParams.TargetTags->HasTag(WooSaGameplayTags::Enemy_Status_Deceived))
    {
        FinalDamage *= 1.1f;
    }

    if (FinalDamage > 0.f)
    {
        OutExecutionOutput.AddOutputModifier(
            FGameplayModifierEvaluatedData(
                UWooSaAttributeSet::GetDamageTakenAttribute(),
                EGameplayModOp::Override,
                FinalDamage));
    }
}
