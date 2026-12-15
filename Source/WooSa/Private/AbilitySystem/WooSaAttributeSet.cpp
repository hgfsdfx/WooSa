// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/WooSaAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "WooSaGameplayTags.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/Actor.h"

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

void UWooSaAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
    Super::PostGameplayEffectExecute(Data);

    if (Data.EvaluatedData.Attribute == GetDamageTakenAttribute())
    {
        const float Damage = GetDamageTaken();

        // 다음 데미지 계산을 위해 초기화
        SetDamageTaken(0.f);
        if (Damage <= 0.f)
        {
            return;
        }

        const float NewHealth = FMath::Clamp(GetCurrentHealth() - Damage,0.f,GetMaxHealth());

        SetCurrentHealth(NewHealth);
    }
    
    // Gameplay Effect로 체력을 직접 변경한 경우
    else if (Data.EvaluatedData.Attribute == GetCurrentHealthAttribute())
    {
        SetCurrentHealth(FMath::Clamp(GetCurrentHealth(), 0.f, GetMaxHealth()));
    }
    else
    {
        return;
    }

    // 체력이 남아 있으면 종료
    if (GetCurrentHealth() > 0.f)
    {
        return;
    }

    // 사망 태그 중복 부여 방지
    if (!Data.Target.HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Dead))
    {
        Data.Target.AddLooseGameplayTag(WooSaGameplayTags::Shared_Status_Dead);
    }
}