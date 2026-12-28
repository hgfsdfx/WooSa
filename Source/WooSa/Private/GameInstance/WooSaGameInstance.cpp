#include "GameInstance/WooSaGameInstance.h"
#include "Engine/DataTable.h"
#include "Engine/CurveTable.h"
#include "UObject/ConstructorHelpers.h"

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

    PlayerProgress.TaoPower -= UpgradeData.TaoPowerCost;

    int32& CurrentLevel = UpgradeLevels.FindOrAdd(UpgradeID);

    ++CurrentLevel;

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
