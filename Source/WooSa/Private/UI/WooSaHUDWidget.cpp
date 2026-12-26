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
#include "GameInstance/WooSaGameInstance.h"
#include "Components/VerticalBox.h"
#include "Components/HorizontalBox.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "TimerManager.h"
#include "Engine/World.h"

void UWooSaHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (APlayerController* PC = GetOwningPlayer())
    {
        PC->OnPossessedPawnChanged.AddUniqueDynamic(this, &UWooSaHUDWidget::HandlePossessedPawnChanged);

        BindToPawn(PC->GetPawn());
    }

    HideKillReward();

    UWooSaGameInstance* GI = Cast<UWooSaGameInstance>(GetGameInstance());
    if (GI)
    {
        BoundGameInstance = GI;
        GI->OnKillRewardReceived.RemoveAll(this);
        GI->OnKillRewardReceived.AddUObject(this,&UWooSaHUDWidget::HandleKillRewardReceived);
    }
}

void UWooSaHUDWidget::NativeDestruct()
{
    if (APlayerController* PC = GetOwningPlayer())
    {
        PC->OnPossessedPawnChanged.RemoveDynamic(this, &UWooSaHUDWidget::HandlePossessedPawnChanged);
    }

    if (BoundGameInstance.IsValid())
    {
        BoundGameInstance->OnKillRewardReceived.RemoveAll(this);
        BoundGameInstance.Reset();
    }

    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(RewardHideTimerHandle);
    }

    UnbindAttributes();
    Super::NativeDestruct();
}

void UWooSaHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    if (!bRewardVisible || !bAnimatingExperience)
    {
        return;
    }

    UpdateExperienceAnimation(InDeltaTime);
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

void UWooSaHUDWidget::HandleKillRewardReceived(int32 GainedGold, int32 GainedExperience, float PreviousProgress, float NewProgress)
{
    if (!VB_KillReward || !PB_Experience)
    {
        return;
    }

    if (!bRewardVisible)
    {
        DisplayedGoldReward = 0;
        DisplayedExperienceReward = 0;
        DisplayedExperienceProgress = PreviousProgress;
        PB_Experience->SetPercent(GetDisplayedExperiencePercent(PreviousProgress));
        VB_KillReward->SetVisibility(ESlateVisibility::HitTestInvisible);
        bRewardVisible = true;
    }

    DisplayedGoldReward += GainedGold;
    DisplayedExperienceReward += GainedExperience;

    RefreshRewardText();

    StartExperienceProgress = DisplayedExperienceProgress;
    TargetExperienceProgress = NewProgress;
    ExperienceAnimationElapsed = 0.f;
    bAnimatingExperience = TargetExperienceProgress > StartExperienceProgress;

    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().SetTimer(RewardHideTimerHandle, this, &UWooSaHUDWidget::HideKillReward, RewardDisplayTime, false);
    }
}

void UWooSaHUDWidget::RefreshRewardText()
{
    if (!TXT_GoldReward || !TXT_ExperienceReward || !HB_GoldReward)
    {
        return;
    }

    if (DisplayedExperienceReward > 0)
    {
        TXT_ExperienceReward->SetVisibility(ESlateVisibility::HitTestInvisible);
        TXT_ExperienceReward->SetText(FText::FromString(FString::Printf(TEXT("+%d"), DisplayedExperienceReward)));
    }
    else
    {
        TXT_ExperienceReward->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (DisplayedGoldReward > 0)
    {
        HB_GoldReward->SetVisibility(ESlateVisibility::HitTestInvisible);
        TXT_GoldReward->SetText(FText::FromString( FString::Printf(TEXT("+%d"), DisplayedGoldReward)));
    }
    else
    {
        HB_GoldReward->SetVisibility(ESlateVisibility::Collapsed);
    }
}

void UWooSaHUDWidget::UpdateExperienceAnimation(float DeltaTime)
{
    if (!PB_Experience)
    {
        return;
    }

    ExperienceAnimationElapsed += DeltaTime;

    const float Alpha = FMath::Clamp(ExperienceAnimationElapsed / FMath::Max(ExperienceAnimationDuration, 0.01f), 0.f, 1.f);

    DisplayedExperienceProgress = FMath::InterpEaseOut(StartExperienceProgress, TargetExperienceProgress, Alpha, 2.f);

    PB_Experience->SetPercent(GetDisplayedExperiencePercent( DisplayedExperienceProgress));

    if (Alpha >= 1.f)
    {
        DisplayedExperienceProgress = TargetExperienceProgress;
        bAnimatingExperience = false;
    }
}

float UWooSaHUDWidget::GetDisplayedExperiencePercent(float Progress) const
{
    if (BoundGameInstance.IsValid() && BoundGameInstance->IsMaxLevel())
    {
        const int32 MaxLevel = BoundGameInstance->GetPlayerProgress().PlayerLevel;

        if (Progress >= static_cast<float>(MaxLevel))
        {
            return 1.f;
        }
    }

    return FMath::Frac(Progress);
}

void UWooSaHUDWidget::HideKillReward()
{
    if (VB_KillReward)
    {
        VB_KillReward->SetVisibility( ESlateVisibility::Collapsed);
    }

    DisplayedGoldReward = 0;
    DisplayedExperienceReward = 0;

    bRewardVisible = false;
    bAnimatingExperience = false;

    ExperienceAnimationElapsed = 0.f;
    StartExperienceProgress = 0.f;
    TargetExperienceProgress = 0.f;
    DisplayedExperienceProgress = 0.f;
}