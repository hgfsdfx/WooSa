// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/WooSaAttributeSet.h"
#include "GameplayEffectExtension.h"

UWooSaAttributeSet::UWooSaAttributeSet()
{
	InitCurrentHealth(1.f);
	InitMaxHealth(1.f);
	InitCurrentTalismans(1.f);
	InitMaxTalismans(1.f);
    InitCurrentPotion(1.f);
	InitMaxPotion(1.f);
	InitAttackPower(1.f);
	InitDefensePower(1.f);
	InitDamageTaken(0.f);
}

void UWooSaAttributeSet::PostGameplayEffectExecute(
    const FGameplayEffectModCallbackData& Data)
{
    Super::PostGameplayEffectExecute(Data);

    if (Data.EvaluatedData.Attribute != GetDamageTakenAttribute())
    {
        return;
    }

    const float Damage = GetDamageTaken();
    SetDamageTaken(0.f);

    if (Damage > 0.f)
    {
        const float NewHealth = FMath::Clamp(GetCurrentHealth() - Damage,0.f,GetMaxHealth());

        SetCurrentHealth(NewHealth);
    }
}