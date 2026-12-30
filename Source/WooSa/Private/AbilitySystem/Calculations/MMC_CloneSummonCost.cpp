#include "AbilitySystem/Calculations/MMC_CloneSummonCost.h"
#include "GameInstance/WooSaGameInstance.h"
#include "GameFramework/Actor.h"

float UMMC_CloneSummonCost::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
    constexpr float BaseCost = 2.f;
    constexpr float AdditionalCost = 1.f;

    const AActor* Caster = Spec.GetContext().GetInstigator();
    if (!IsValid(Caster))
    {
        return -BaseCost;
    }

    const UWooSaGameInstance* GI = Caster->GetGameInstance<UWooSaGameInstance>();
    if (!IsValid(GI))
    {
        return -BaseCost;
    }

    const bool bAdditionalClone = GI->GetUpgradeLevel(TEXT("Clone.AdditionalClone")) > 0;
    const float TotalCost = BaseCost + (bAdditionalClone ? AdditionalCost : 0.f);

    return -TotalCost;
}