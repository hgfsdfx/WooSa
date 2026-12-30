#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "MMC_CloneSummonCost.generated.h"

UCLASS()
class WOOSA_API UMMC_CloneSummonCost : public UGameplayModMagnitudeCalculation
{
    GENERATED_BODY()

public:

    virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
};