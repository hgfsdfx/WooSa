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
    TArray<ABaseCharacter*> SpawnClones(
        TSubclassOf<ABaseCharacter> CloneClass,
        int32 NumToSpawn,
        float SpawnRadius
    );
};
