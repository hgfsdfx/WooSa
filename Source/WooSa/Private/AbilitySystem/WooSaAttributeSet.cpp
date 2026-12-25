// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/WooSaAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "WooSaGameplayTags.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/Actor.h"
#include "Characters/EnemyCharacter.h"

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
        AEnemyCharacter* DeadEnemy = Cast<AEnemyCharacter>(Data.Target.GetAvatarActor());
        UAbilitySystemComponent* SourceASC = Data.EffectSpec.GetContext().GetOriginalInstigatorAbilitySystemComponent();
        AActor* Attacker = IsValid(SourceASC) ? SourceASC->GetAvatarActor() : Data.EffectSpec.GetContext().GetOriginalInstigator();

        Data.Target.AddLooseGameplayTag(WooSaGameplayTags::Shared_Status_Dead);

        if (IsValid(DeadEnemy))
        {
            DeadEnemy->GrantDeathReward(Attacker);
        }
    }
}

void UWooSaAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
    Super::PreAttributeChange(Attribute, NewValue);

    if (Attribute == GetCurrentHealthAttribute())
    {
        NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
    }
    else if (Attribute == GetCurrentTalismansAttribute())
    {
        NewValue = FMath::Clamp(NewValue, 0.f, GetMaxTalismans());
    }
    else if (Attribute == GetCurrentPotionAttribute())
    {
        NewValue = FMath::Clamp(NewValue, 0.f, GetMaxPotion());
    }
    else if (Attribute == GetDefensePowerAttribute() || Attribute == GetMaxHealthAttribute())
    {
        NewValue = FMath::Max(NewValue, 1.f);
    }
    else if (Attribute == GetAttackPowerAttribute() || Attribute == GetMaxTalismansAttribute() || Attribute == GetMaxPotionAttribute())
    {
        NewValue = FMath::Max(NewValue, 0.f);
    }
}

void UWooSaAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
    Super::PostAttributeChange(Attribute, OldValue, NewValue);

    if (Attribute == GetMaxHealthAttribute())
    {
        if (GetCurrentHealth() > NewValue)
        {
            SetCurrentHealth(NewValue);
        }
    }
    else if (Attribute == GetMaxTalismansAttribute())
    {
        if (GetCurrentTalismans() > NewValue)
        {
            SetCurrentTalismans(NewValue);
        }
    }
    else if (Attribute == GetMaxPotionAttribute())
    {
        if (GetCurrentPotion() > NewValue)
        {
            SetCurrentPotion(NewValue);
        }
    }
}