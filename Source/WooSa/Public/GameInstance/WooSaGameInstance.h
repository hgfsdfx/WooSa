#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "WooSaTypes/WooSaStructTypes.h"
#include "WooSaTypes/WooSaItemTypes.h"
#include "WooSaGameInstance.generated.h"

class UDataTable;
class UCurveTable;
class AWooSaCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerProgressChanged, FWooSaPlayerProgressData, ProgressData);
DECLARE_MULTICAST_DELEGATE_FourParams(FOnKillRewardReceived, int32, int32, float, float);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryChanged);

UCLASS()
class WOOSA_API UWooSaGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    UWooSaGameInstance();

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

    UFUNCTION(BlueprintPure, Category = "WooSa|Upgrade")
    int32 GetUpgradeLevel(FName UpgradeID) const;

    UFUNCTION(BlueprintPure, Category = "WooSa|Upgrade")
    bool GetUpgradeData(FName UpgradeID, FWooSaUpgradeData& OutData) const;

    UFUNCTION(BlueprintPure, Category = "WooSa|Upgrade")
    bool AreUpgradeRequirementsMet(FName UpgradeID) const;

    UFUNCTION(BlueprintPure, Category = "WooSa|Upgrade")
    bool CanUpgrade(FName UpgradeID) const;

    UFUNCTION(BlueprintCallable, Category = "WooSa|Upgrade")
    bool TryUpgrade(FName UpgradeID);

    bool GetUpgradeStatValue(FName UpgradeID, int32 UpgradeLevel, float& OutValue) const;

    void ApplyAllStatUpgrades(AWooSaCharacter* TargetCharacter) const;

    UPROPERTY(BlueprintAssignable, Category = "WooSa|Inventory")
    FOnInventoryChanged OnInventoryChanged;

    UFUNCTION(BlueprintCallable, Category = "WooSa|Inventory")
    bool AddItem(FName ItemID, int32 Amount = 1);

    UFUNCTION(BlueprintCallable, Category = "WooSa|Inventory")
    bool RemoveItem(FName ItemID, int32 Amount = 1);

    UFUNCTION(BlueprintPure, Category = "WooSa|Inventory")
    int32 GetItemCount(FName ItemID) const;

    UFUNCTION(BlueprintPure, Category = "WooSa|Inventory")
    TArray<FWooSaInventorySlot> GetInventorySlots() const
    {
        return InventorySlots;
    }

    UFUNCTION(BlueprintPure, Category = "WooSa|Inventory")
    bool GetItemData(FName ItemID, FWooSaItemData& OutData) const;

    UFUNCTION(BlueprintPure, Category = "WooSa|Inventory")
    int32 GetMaxInventorySlots() const
    {
        return MaxInventorySlots;
    }

    UFUNCTION(BlueprintPure, Category = "WooSa|Inventory")
    int32 GetUsedInventorySlots() const
    {
        return InventorySlots.Num();
    }

    UFUNCTION(BlueprintPure, Category = "WooSa|Inventory")
    bool IsInventoryFull() const
    {
        return InventorySlots.Num() >= MaxInventorySlots;
    }

private:
    UPROPERTY(Transient)
    FName LastRestMapName = NAME_None;

    UPROPERTY(Transient)
    FTransform LastRestTransform = FTransform::Identity;

    UPROPERTY(Transient)
    bool bHasLastRestPoint = false;

    UPROPERTY(Transient)
    FWooSaPlayerProgressData PlayerProgress;

    UPROPERTY(Transient)
    TMap<FName, int32> UpgradeLevels;

    UPROPERTY()
    TObjectPtr<UDataTable> UpgradeDataTable;

    UPROPERTY()
    TObjectPtr<UCurveTable> StatusCurveTable;

    UPROPERTY(Transient)
    TArray<FWooSaInventorySlot> InventorySlots;

    UPROPERTY()
    TObjectPtr<UDataTable> ItemDataTable = nullptr;

    bool ApplyStatUpgrade(AWooSaCharacter* TargetCharacter, FName UpgradeID, int32 UpgradeLevel, bool bRestoreToFull) const;
    
    static constexpr int32 MaxPlayerLevel = 35;
    static constexpr int32 MaxGold = 999999;
    static constexpr int32 MaxInventorySlots = 50;
    static constexpr int32 MaxItemQuantity = 999;
    static constexpr int32 BaseRequiredExperience = 1000;
    static constexpr int32 ExperienceIncreasePerLevel = 100;
    static constexpr int32 TaoPowerPerLevel = 1;
    int32 ProcessExperience(int32 Amount);
    float GetTotalExperienceProgress() const;
    void NotifyProgressChanged();
};