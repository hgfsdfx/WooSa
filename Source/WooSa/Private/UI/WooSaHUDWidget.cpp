// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WooSaHUDWidget.h"
#include "AbilitySystem/WooSaAttributeSet.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Components/Combat/WooSaCombatComponent.h"
#include "GameplayEffect.h"
#include "Items/Weapons/WooSaWeapon.h"

void UWooSaHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (APlayerController* PC = GetOwningPlayer())
    {
        PC->OnPossessedPawnChanged.AddUniqueDynamic(this, &UWooSaHUDWidget::HandlePossessedPawnChanged);

        BindToPawn(PC->GetPawn());
    }
}

void UWooSaHUDWidget::NativeDestruct()
{
    if (APlayerController* PC = GetOwningPlayer())
    {
        PC->OnPossessedPawnChanged.RemoveDynamic(this, &UWooSaHUDWidget::HandlePossessedPawnChanged);
    }

    UnbindAttributes();
    Super::NativeDestruct();
}

AWooSaWeapon* UWooSaHUDWidget::GetHUDWeapon() const
{
    const APawn* PlayerPawn = GetOwningPlayerPawn();
    if (!PlayerPawn)
    {
        return nullptr;
    }

    const UWooSaCombatComponent* CombatComponent = PlayerPawn->FindComponentByClass<UWooSaCombatComponent>();

    return CombatComponent ? CombatComponent->GetWooSaCurrentEquippedWeapon() : nullptr;
}

float UWooSaHUDWidget::GetSkillCooldownRemaining(FGameplayTag CooldownTag) const
{
    const UAbilitySystemComponent* ASC = BoundASC.Get();
    if (!ASC || !CooldownTag.IsValid())
    {
        return 0.f;
    }

    FGameplayTagContainer CooldownTags;
    CooldownTags.AddTag(CooldownTag);

    const FGameplayEffectQuery Query = FGameplayEffectQuery::MakeQuery_MatchAnyOwningTags(CooldownTags);

    float LongestRemaining = 0.f;
    for (const float Remaining : ASC->GetActiveEffectsTimeRemaining(Query))
    {
        LongestRemaining = FMath::Max(LongestRemaining, Remaining);
    }

    return LongestRemaining;
}

void UWooSaHUDWidget::HandlePossessedPawnChanged(APawn* OldPawn, APawn* NewPawn)
{
    BindToPawn(NewPawn);
}

void UWooSaHUDWidget::BindToPawn(APawn* Pawn)
{
    UnbindAttributes();

    UAbilitySystemComponent* ASC = Pawn ? UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Pawn) : nullptr;

    if (!ASC)
    {
        UpdateHealth(0.f, 0.f);
        UpdateTalismans(0);
        return;
    }

    BoundASC = ASC;

    ASC->GetGameplayAttributeValueChangeDelegate(UWooSaAttributeSet::GetCurrentHealthAttribute()).AddUObject(this, &UWooSaHUDWidget::HandleHealthChanged);
    ASC->GetGameplayAttributeValueChangeDelegate(UWooSaAttributeSet::GetMaxHealthAttribute()).AddUObject(this, &UWooSaHUDWidget::HandleHealthChanged);
    ASC->GetGameplayAttributeValueChangeDelegate(UWooSaAttributeSet::GetCurrentTalismansAttribute()).AddUObject(this, &UWooSaHUDWidget::HandleTalismansChanged);

    // 이미 초기화된 캐릭터도 첫 화면부터 현재 값이 보이도록 한다.
    RefreshHealth();

    const float Talismans = ASC->GetNumericAttribute(UWooSaAttributeSet::GetCurrentTalismansAttribute());

    UpdateTalismans(FMath::Max(0, FMath::FloorToInt(Talismans)));
}

void UWooSaHUDWidget::UnbindAttributes()
{
    if (UAbilitySystemComponent* ASC = BoundASC.Get())
    {
        ASC->GetGameplayAttributeValueChangeDelegate(UWooSaAttributeSet::GetCurrentHealthAttribute()).RemoveAll(this);
        ASC->GetGameplayAttributeValueChangeDelegate(UWooSaAttributeSet::GetMaxHealthAttribute()).RemoveAll(this);
        ASC->GetGameplayAttributeValueChangeDelegate(UWooSaAttributeSet::GetCurrentTalismansAttribute()).RemoveAll(this);
    }

    BoundASC.Reset();
}

void UWooSaHUDWidget::RefreshHealth()
{
    if (UAbilitySystemComponent* ASC = BoundASC.Get())
    {
        const float Current = ASC->GetNumericAttribute(UWooSaAttributeSet::GetCurrentHealthAttribute());
        const float Max = ASC->GetNumericAttribute(UWooSaAttributeSet::GetMaxHealthAttribute());

        UpdateHealth(Current, Max);
    }
}

void UWooSaHUDWidget::HandleHealthChanged(const FOnAttributeChangeData& Data)
{
    RefreshHealth();
}

void UWooSaHUDWidget::HandleTalismansChanged(const FOnAttributeChangeData& Data)
{
    UpdateTalismans(FMath::Max(0, FMath::FloorToInt(Data.NewValue)));
}
