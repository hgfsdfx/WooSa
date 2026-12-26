#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "WooSaTypes/WooSaStructTypes.h"
#include "WooSaGameInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerProgressChanged, FWooSaPlayerProgressData, ProgressData);
DECLARE_MULTICAST_DELEGATE_FourParams(FOnKillRewardReceived, int32, int32, float, float);

UCLASS()
class WOOSA_API UWooSaGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    void SetLastRestPoint(FName InMapName, const FTransform& InTransform);
    bool GetLastRestPoint(FName CurrentMapName,FTransform& OutTransform) const;

    UPROPERTY(BlueprintAssignable, Category = "WooSa|Progress")
    FOnPlayerProgressChanged OnPlayerProgressChanged;

    FOnKillRewardReceived OnKillRewardReceived;

    void GrantKillReward(int32 GoldAmount, int32 ExperienceAmount);

    UFUNCTION(BlueprintCallable, Category = "WooSa|Progress")
    void AddGold(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "WooSa|Progress")
    void AddExperience(int32 Amount);

    void ApplyDeathPenalty();

    UFUNCTION(BlueprintPure, Category = "WooSa|Progress")
    FWooSaPlayerProgressData GetPlayerProgress() const { return PlayerProgress; }

    UFUNCTION(BlueprintPure, Category = "WooSa|Progress")
    int32 GetRequiredExperience() const;

    UFUNCTION(BlueprintPure, Category = "WooSa|Progress")
    bool IsMaxLevel() const { return PlayerProgress.PlayerLevel >= MaxPlayerLevel; }

    UFUNCTION(BlueprintPure, Category = "WooSa|Progress")
    float GetExperiencePercent() const;

private:
    UPROPERTY(Transient)
    FName LastRestMapName = NAME_None;

    UPROPERTY(Transient)
    FTransform LastRestTransform = FTransform::Identity;

    UPROPERTY(Transient)
    bool bHasLastRestPoint = false;

    UPROPERTY(Transient)
    FWooSaPlayerProgressData PlayerProgress;
    
    static constexpr int32 MaxPlayerLevel = 35;
    static constexpr int32 MaxGold = 999999;
    static constexpr int32 BaseRequiredExperience = 1000;
    static constexpr int32 ExperienceIncreasePerLevel = 100;
    static constexpr int32 TaoPowerPerLevel = 1;
    int32 ProcessExperience(int32 Amount);
    float GetTotalExperienceProgress() const;
    void NotifyProgressChanged();
};