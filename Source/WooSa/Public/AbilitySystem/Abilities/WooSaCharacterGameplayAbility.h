// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/WooSaGameplayAbility.h"
#include "WooSaCharacterGameplayAbility.generated.h"

class AWooSaCharacter;
class AWooSaController;

/**
 * 
 */
UCLASS()
class WOOSA_API UWooSaCharacterGameplayAbility : public UWooSaGameplayAbility
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "WooSa|Ability")
	AWooSaCharacter* GetWooSaCharacterFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "WooSa|Ability")
	AWooSaController* GetWooSaControllerFromActorInfo();

	UFUNCTION(BlueprintPure, Category = "WooSa|Ability")
	UWooSaCombatComponent* GetWooSaCombatComponentFromActorInfo();

private:
	TWeakObjectPtr<AWooSaCharacter> CachedWooSaCharacter;
	TWeakObjectPtr<AWooSaController> CachedWooSaController;
};