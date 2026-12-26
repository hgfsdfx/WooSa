#include "GameInstance/WooSaGameInstance.h"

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
