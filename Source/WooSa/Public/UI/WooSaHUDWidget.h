// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "WooSaHUDWidget.generated.h"

class APawn;
class UAbilitySystemComponent;
class AWooSaWeapon;
struct FOnAttributeChangeData;
class UVerticalBox;
class UHorizontalBox;
class UProgressBar;
class UTextBlock;
class UWooSaGameInstance;

UCLASS()
class WOOSA_API UWooSaHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    UFUNCTION(BlueprintImplementableEvent, Category = "WooSa|HUD")
    void UpdateHealth(float CurrentHealth, float MaxHealth);

    UFUNCTION(BlueprintImplementableEvent, Category = "WooSa|HUD")
    void UpdateTalismans(int32 CurrentTalismans);

    UFUNCTION(BlueprintPure, Category = "WooSa|HUD")
    AWooSaWeapon* GetHUDWeapon() const;

    UFUNCTION(BlueprintPure, Category = "WooSa|HUD")
    float GetSkillCooldownRemaining(FGameplayTag CooldownTag) const;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UVerticalBox> VB_KillReward;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UProgressBar> PB_Experience;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> TXT_ExperienceReward;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UHorizontalBox> HB_GoldReward;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UTextBlock> TXT_GoldReward;

    UPROPERTY(EditDefaultsOnly, Category = "WooSa|KillReward", meta = (ClampMin = "0.1"))
    float RewardDisplayTime = 3.f;

    UPROPERTY(EditDefaultsOnly, Category = "WooSa|KillReward", meta = (ClampMin = "0.01"))
    float ExperienceAnimationDuration = 0.4f;

private:
    UFUNCTION()
    void HandlePossessedPawnChanged(APawn* OldPawn, APawn* NewPawn);

    void BindToPawn(APawn* Pawn);
    void UnbindAttributes();
    void RefreshHealth();
    void HandleHealthChanged(const FOnAttributeChangeData& Data);
    void HandleTalismansChanged(const FOnAttributeChangeData& Data);

    TWeakObjectPtr<UAbilitySystemComponent> BoundASC;

    TWeakObjectPtr<UWooSaGameInstance> BoundGameInstance;

    int32 DisplayedGoldReward = 0;
    int32 DisplayedExperienceReward = 0;
    float DisplayedExperienceProgress = 0.f;
    float StartExperienceProgress = 0.f;
    float TargetExperienceProgress = 0.f;
    float ExperienceAnimationElapsed = 0.f;
    bool bRewardVisible = false;
    bool bAnimatingExperience = false;

    FTimerHandle RewardHideTimerHandle;

    void HandleKillRewardReceived(int32 GainedGold, int32 GainedExperience, float PreviousProgress, float NewProgress);
    void RefreshRewardText();
    void UpdateExperienceAnimation(float DeltaTime);
    float GetDisplayedExperiencePercent(float Progress) const;
    void HideKillReward();
};
