// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/WooSaGameplayAbility.h"
#include "WooSaCloneSummonAbility.generated.h"

class ABaseCharacter;

/**
 * 
 */
UCLASS()
class WOOSA_API UWooSaCloneSummonAbility : public UWooSaGameplayAbility
{
	GENERATED_BODY()
	
public:
    UFUNCTION(BlueprintCallable, Category = "WooSa|Clone Summon")
    TArray<ABaseCharacter*> SpawnClones(TSubclassOf<ABaseCharacter> CloneClass, int32 NumToSpawn, float SpawnRadius);

    UFUNCTION(BlueprintPure, Category = "WooSa|Clone Summon")
    float GetCloneStatRatio() const;

    UFUNCTION(BlueprintPure, Category = "WooSa|Clone Summon")
    float GetCloneDuration() const;

    UFUNCTION(BlueprintPure, Category = "WooSa|Clone Summon")
    int32 GetCloneCount() const;

    UFUNCTION(BlueprintPure, Category = "WooSa|Clone Summon")
    bool IsCloneExplosionUnlocked() const;

protected:

    UPROPERTY(EditDefaultsOnly, Category = "WooSa|Clone Settings")
    float BaseStatRatio = 0.5f;

    UPROPERTY(EditDefaultsOnly, Category = "WooSa|Clone Settings")
    float UpgradedStatRatio = 0.7f;

    UPROPERTY(EditDefaultsOnly, Category = "WooSa|Clone Settings")
    float BaseDuration = 10.f;

    UPROPERTY(EditDefaultsOnly, Category = "WooSa|Clone Settings")
    float UpgradedDuration = 15.f;

    UPROPERTY(EditDefaultsOnly, Category = "WooSa|Clone Settings")
    int32 BaseCloneCount = 1;

    UPROPERTY(EditDefaultsOnly, Category = "WooSa|Clone Settings")
    int32 UpgradedCloneCount = 2;

private:

    bool HasCloneUpgrade(FName UpgradeID) const;
};
