#include "GameInstance/WooSaGameInstance.h"
#include "Engine/DataTable.h"
#include "Engine/CurveTable.h"
#include "UObject/ConstructorHelpers.h"
#include "Characters/WooSaCharacter.h"
#include "AbilitySystem/WooSaAbilitySystemComponent.h"
#include "AbilitySystem/WooSaAttributeSet.h"
#include "Kismet/GameplayStatics.h"

UWooSaGameInstance::UWooSaGameInstance()
{
    static ConstructorHelpers::FObjectFinder<UDataTable> UpgradeTableFinder(TEXT("/Game/PlayerCharacter/Upgrade/DT_WooSaUpgrade.DT_WooSaUpgrade"));
    if (UpgradeTableFinder.Succeeded())
    {
        UpgradeDataTable = UpgradeTableFinder.Object;
    }

    static ConstructorHelpers::FObjectFinder<UCurveTable> StatusTableFinder(TEXT("/Game/PlayerCharacter/GameplayEffect/CT_WooSaStatus.CT_WooSaStatus"));
    if (StatusTableFinder.Succeeded())
    {
        StatusCurveTable = StatusTableFinder.Object;
    }

    static ConstructorHelpers::FObjectFinder<UDataTable> ItemTableFinder(TEXT("/Game/PlayerCharacter/Inventory/DT_WooSaItem.DT_WooSaItem"));
    if (ItemTableFinder.Succeeded())
    {
        ItemDataTable = ItemTableFinder.Object;

        UE_LOG(LogTemp, Display,
            TEXT("[Inventory] Item DataTable Loaded! Item Count: %d"),
            ItemDataTable->GetRowNames().Num());
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[Inventory] Failed to load Item DataTable!"));
    }
}

void UWooSaGameInstance::SetLastRestPoint(FName InMapName, const FTransform& InTransform)
{
    LastRestMapName = InMapName;
    LastRestTransform = InTransform;

    bHasLastRestPoint = true;
}

bool UWooSaGameInstance::GetLastRestPoint(FName CurrentMapName, FTransform& OutTransform) const
{
    if (!bHasLastRestPoint || LastRestMapName != CurrentMapName)
    {
        return false;
    }

    OutTransform = LastRestTransform;

    return true;
}

void UWooSaGameInstance::GrantKillReward(int32 GoldAmount, int32 ExperienceAmount)
{
    const int32 PreviousGold = PlayerProgress.Gold;
    const float PreviousProgress = GetTotalExperienceProgress();

    if (GoldAmount > 0)
    {
        PlayerProgress.Gold += FMath::Min(GoldAmount, MaxGold - PlayerProgress.Gold);
    }

    const int32 GainedExperience = ProcessExperience(ExperienceAmount);
    const int32 GainedGold = PlayerProgress.Gold - PreviousGold;
    const float NewProgress = GetTotalExperienceProgress();

    NotifyProgressChanged();

    if (GainedGold > 0 || GainedExperience > 0)
    {
        OnKillRewardReceived.Broadcast(GainedGold, GainedExperience, PreviousProgress, NewProgress);
    }
}

void UWooSaGameInstance::AddGold(int32 Amount)
{
    if (Amount <= 0 || PlayerProgress.Gold >= MaxGold)
    {
        return;
    }

    PlayerProgress.Gold += FMath::Min(Amount, MaxGold - PlayerProgress.Gold);

    NotifyProgressChanged();
}

void UWooSaGameInstance::AddExperience(int32 Amount)
{
    if (Amount <= 0 || IsMaxLevel())
    {
        return;
    }

    ProcessExperience(Amount);

    NotifyProgressChanged();
}

void UWooSaGameInstance::ApplyDeathPenalty()
{
    PlayerProgress.Gold /= 2;

    PlayerProgress.CurrentExperience /= 2;

    NotifyProgressChanged();
}

int32 UWooSaGameInstance::GetRequiredExperience() const
{
    if (IsMaxLevel())
    {
        return 0;
    }

    return BaseRequiredExperience + PlayerProgress.PlayerLevel * ExperienceIncreasePerLevel;
}

float UWooSaGameInstance::GetExperiencePercent() const
{
    if (IsMaxLevel())
    {
        return 1.f;
    }

    const int32 RequiredExperience = GetRequiredExperience();
    if (RequiredExperience <= 0)
    {
        return 0.f;
    }

    return FMath::Clamp(static_cast<float>(PlayerProgress.CurrentExperience) / RequiredExperience, 0.f, 1.f);
}

int32 UWooSaGameInstance::GetUpgradeLevel(FName UpgradeID) const
{
    return UpgradeLevels.FindRef(UpgradeID);
}

bool UWooSaGameInstance::GetUpgradeData(FName UpgradeID, FWooSaUpgradeData& OutData) const
{
    OutData = FWooSaUpgradeData{};

    if (!UpgradeDataTable || UpgradeID.IsNone())
    {
        return false;
    }

    const FWooSaUpgradeData* UpgradeData = UpgradeDataTable->FindRow<FWooSaUpgradeData>(UpgradeID, TEXT("GetUpgradeData"), false);
    if (!UpgradeData)
    {
        return false;
    }

    OutData = *UpgradeData;

    return true;
}

bool UWooSaGameInstance::AreUpgradeRequirementsMet(FName UpgradeID) const
{
    FWooSaUpgradeData UpgradeData;

    if (!GetUpgradeData(UpgradeID, UpgradeData))
    {
        return false;
    }

    for (const FName& RequiredID : UpgradeData.RequiredUpgrades)
    {
        FWooSaUpgradeData RequiredData;

        if (!GetUpgradeData(RequiredID, RequiredData))
        {
            return false;
        }

        if (GetUpgradeLevel(RequiredID) < RequiredData.MaxLevel)
        {
            return false;
        }
    }

    return true;
}

bool UWooSaGameInstance::CanUpgrade(FName UpgradeID) const
{
    FWooSaUpgradeData UpgradeData;

    if (!GetUpgradeData(UpgradeID, UpgradeData))
    {
        return false;
    }

    if (UpgradeData.MaxLevel <= 0 || UpgradeData.TaoPowerCost <= 0)
    {
        return false;
    }

    if (GetUpgradeLevel(UpgradeID) >= UpgradeData.MaxLevel)
    {
        return false;
    }

    if (PlayerProgress.TaoPower < UpgradeData.TaoPowerCost)
    {
        return false;
    }

    if (!AreUpgradeRequirementsMet(UpgradeID))
    {
        return false;
    }

    return true;
}

bool UWooSaGameInstance::TryUpgrade(FName UpgradeID)
{
    if (!CanUpgrade(UpgradeID))
    {
        return false;
    }

    FWooSaUpgradeData UpgradeData;
    if (!GetUpgradeData(UpgradeID, UpgradeData))
    {
        return false;
    }

    const int32 CurrentLevel = GetUpgradeLevel(UpgradeID);
    const int32 NextLevel = CurrentLevel + 1;

    if (UpgradeData.UpgradeType != EWooSaUpgradeType::Skill)
    {
        AWooSaCharacter* PlayerCharacter = Cast<AWooSaCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));

        if (!IsValid(PlayerCharacter))
        {
            return false;
        }

        if (!ApplyStatUpgrade(PlayerCharacter, UpgradeID, NextLevel, false))
        {
            return false;
        }
    }

    PlayerProgress.TaoPower -= UpgradeData.TaoPowerCost;

    UpgradeLevels.Add(UpgradeID, NextLevel);

    NotifyProgressChanged();

    return true;
}

bool UWooSaGameInstance::GetUpgradeStatValue(FName UpgradeID, int32 UpgradeLevel, float& OutValue) const
{
    OutValue = 0.f;

    if (!StatusCurveTable)
    {
        return false;
    }

    FWooSaUpgradeData UpgradeData;

    if (!GetUpgradeData(UpgradeID, UpgradeData))
    {
        return false;
    }

    if (UpgradeData.UpgradeType == EWooSaUpgradeType::Skill || UpgradeData.StatCurveRow.IsNone() || UpgradeLevel < 0 || UpgradeLevel > UpgradeData.MaxLevel)
    {
        return false;
    }

    const FRealCurve* Curve = StatusCurveTable->FindCurve(UpgradeData.StatCurveRow, TEXT("GetUpgradeStatValue"), false);
    if (!Curve)
    {
        return false;
    }

    const float CurveLevel = static_cast<float>(UpgradeLevel + 1);

    OutValue = Curve->Eval(CurveLevel);

    return FMath::IsFinite(OutValue);
}

void UWooSaGameInstance::ApplyAllStatUpgrades(AWooSaCharacter* TargetCharacter) const
{
    if (!IsValid(TargetCharacter) || !TargetCharacter->IsPlayerControlled())
    {
        return;
    }

    for (const TPair<FName, int32>& Pair : UpgradeLevels)
    {
        const FName UpgradeID = Pair.Key;
        const int32 UpgradeLevel = Pair.Value;

        if (UpgradeLevel <= 0)
        {
            continue;
        }

        FWooSaUpgradeData UpgradeData;

        if (!GetUpgradeData(UpgradeID, UpgradeData))
        {
            continue;
        }

        if (UpgradeData.UpgradeType == EWooSaUpgradeType::Skill)
        {
            continue;
        }

        ApplyStatUpgrade(TargetCharacter, UpgradeID, UpgradeLevel, true);
    }
}

bool UWooSaGameInstance::ApplyStatUpgrade(AWooSaCharacter* TargetCharacter, FName UpgradeID, int32 UpgradeLevel, bool bRestoreToFull) const
{
    if (!IsValid(TargetCharacter) || !TargetCharacter->IsPlayerControlled())
    {
        return false;
    }

    UWooSaAbilitySystemComponent* ASC = TargetCharacter->GetWooSaAbilitySystemComponent();
    UWooSaAttributeSet* AttributeSet = TargetCharacter->GetWooSaAttributeSet();

    if (!IsValid(ASC) || !IsValid(AttributeSet))
    {
        return false;
    }

    FWooSaUpgradeData UpgradeData;
    if (!GetUpgradeData(UpgradeID, UpgradeData))
    {
        return false;
    }

    if (UpgradeData.UpgradeType == EWooSaUpgradeType::Skill)
    {
        return false;
    }

    float NewStatValue = 0.f;

    if (!GetUpgradeStatValue(UpgradeID, UpgradeLevel, NewStatValue))
    {
        return false;
    }

    switch (UpgradeData.UpgradeType)
    {
    case EWooSaUpgradeType::AttackPower:
    {
        ASC->SetNumericAttributeBase(UWooSaAttributeSet::GetAttackPowerAttribute(), NewStatValue);
        break;
    }

    case EWooSaUpgradeType::DefensePower:
    {
        ASC->SetNumericAttributeBase(UWooSaAttributeSet::GetDefensePowerAttribute(), NewStatValue);
        break;
    }

    case EWooSaUpgradeType::MaxHealth:
    {
        const float OldMaxHealth = AttributeSet->GetMaxHealth();
        const float OldCurrentHealth = AttributeSet->GetCurrentHealth();

        ASC->SetNumericAttributeBase(UWooSaAttributeSet::GetMaxHealthAttribute(), NewStatValue);

        const float NewMaxHealth = AttributeSet->GetMaxHealth();
        const float HealthIncrease = NewMaxHealth - OldMaxHealth;

        const float NewCurrentHealth = bRestoreToFull ? NewMaxHealth : FMath::Clamp(OldCurrentHealth + HealthIncrease, 0.f, NewMaxHealth);

        ASC->SetNumericAttributeBase(UWooSaAttributeSet::GetCurrentHealthAttribute(), NewCurrentHealth);

        break;
    }

    case EWooSaUpgradeType::MaxTalismans:
    {
        const float OldMaxTalismans = AttributeSet->GetMaxTalismans();
        const float OldCurrentTalismans = AttributeSet->GetCurrentTalismans();

        ASC->SetNumericAttributeBase(UWooSaAttributeSet::GetMaxTalismansAttribute(), NewStatValue);

        const float NewMaxTalismans = AttributeSet->GetMaxTalismans();
        const float TalismansIncrease = NewMaxTalismans - OldMaxTalismans;

        const float NewCurrentTalismans = bRestoreToFull ? NewMaxTalismans : FMath::Clamp(OldCurrentTalismans + TalismansIncrease, 0.f, NewMaxTalismans);

        ASC->SetNumericAttributeBase(UWooSaAttributeSet::GetCurrentTalismansAttribute(), NewCurrentTalismans);

        break;
    }

    default:
        return false;
    }

    return true;
}

int32 UWooSaGameInstance::ProcessExperience(int32 Amount)
{
    if (Amount <= 0 || IsMaxLevel())
    {
        return 0;
    }

    int64 AccumulatedExperience = static_cast<int64>(PlayerProgress.CurrentExperience) + Amount;

    while (!IsMaxLevel())
    {
        const int32 RequiredExperience = GetRequiredExperience();

        if (AccumulatedExperience < RequiredExperience)
        {
            break;
        }

        AccumulatedExperience -= RequiredExperience;
        PlayerProgress.PlayerLevel++;
        PlayerProgress.TaoPower += TaoPowerPerLevel;
    }

    if (IsMaxLevel())
    {
        const int32 GainedExperience = Amount - static_cast<int32>(AccumulatedExperience);
        PlayerProgress.CurrentExperience = 0;
        return GainedExperience;
    }

    PlayerProgress.CurrentExperience = static_cast<int32>(AccumulatedExperience);

    return Amount;
}

float UWooSaGameInstance::GetTotalExperienceProgress() const
{
    if (IsMaxLevel())
    {
        return static_cast<float>(MaxPlayerLevel);
    }

    return static_cast<float>(PlayerProgress.PlayerLevel) + GetExperiencePercent();
}

void UWooSaGameInstance::NotifyProgressChanged()
{
    OnPlayerProgressChanged.Broadcast(PlayerProgress);
}

// ------- 아이템 --------
bool UWooSaGameInstance::GetItemData(
    FName ItemID,
    FWooSaItemData& OutData) const
{
    OutData = FWooSaItemData{};

    if (!IsValid(ItemDataTable) || ItemID.IsNone())
    {
        return false;
    }

    const FWooSaItemData* FoundData =
        ItemDataTable->FindRow<FWooSaItemData>(
            ItemID,
            TEXT("GetItemData"),
            false
        );

    if (!FoundData)
    {
        return false;
    }

    OutData = *FoundData;

    return true;
}

int32 UWooSaGameInstance::GetItemCount(FName ItemID) const
{
    if (ItemID.IsNone())
    {
        return 0;
    }

    int32 TotalCount = 0;

    for (const FWooSaInventorySlot& Slot : InventorySlots)
    {
        if (Slot.ItemID == ItemID)
        {
            TotalCount += Slot.Quantity;
        }
    }

    return TotalCount;
}

bool UWooSaGameInstance::AddItem(FName ItemID, int32 Amount)
{
    if (ItemID.IsNone() || Amount <= 0)
    {
        return false;
    }

    FWooSaItemData ItemData;

    if (!GetItemData(ItemID, ItemData))
    {
        return false;
    }

    const int32 MaxStack = FMath::Min(
        ItemData.MaxStack,
        MaxItemQuantity
    );

    if (MaxStack <= 0)
    {
        return false;
    }

    FWooSaInventorySlot* ExistingSlot =
        InventorySlots.FindByPredicate(
            [ItemID](const FWooSaInventorySlot& Slot)
            {
                return Slot.ItemID == ItemID;
            }
        );

    if (ExistingSlot)
    {
        if (Amount > MaxStack - ExistingSlot->Quantity)
        {
            return false;
        }

        ExistingSlot->Quantity += Amount;
    }
    else
    {
        if (IsInventoryFull())
        {
            return false;
        }

        if (Amount > MaxStack)
        {
            return false;
        }

        FWooSaInventorySlot& NewSlot =
            InventorySlots.AddDefaulted_GetRef();

        NewSlot.ItemID = ItemID;
        NewSlot.Quantity = Amount;
    }

    OnInventoryChanged.Broadcast();

    return true;
}

bool UWooSaGameInstance::RemoveItem(FName ItemID, int32 Amount)
{
    if (ItemID.IsNone() || Amount <= 0)
    {
        return false;
    }

    if (GetItemCount(ItemID) < Amount)
    {
        return false;
    }

    int32 RemainingAmount = Amount;

    for (int32 Index = InventorySlots.Num() - 1;
         Index >= 0 && RemainingAmount > 0;
         --Index)
    {
        FWooSaInventorySlot& Slot = InventorySlots[Index];

        if (Slot.ItemID != ItemID)
        {
            continue;
        }

        const int32 RemoveAmount =
            FMath::Min(Slot.Quantity, RemainingAmount);

        Slot.Quantity -= RemoveAmount;
        RemainingAmount -= RemoveAmount;

        if (Slot.Quantity <= 0)
        {
            InventorySlots.RemoveAt(Index);
        }
    }

    OnInventoryChanged.Broadcast();

    return true;
}
// --------------------