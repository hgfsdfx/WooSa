// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Combat/PawnCombatComponent.h"
#include "WooSaCombatComponent.generated.h"

class AWooSaWeapon;

/**
 * 
 */
UCLASS()
class WOOSA_API UWooSaCombatComponent : public UPawnCombatComponent
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "WooSa|Combat")
	AWooSaWeapon* GetWooSaCarriedWeaponByTag(FGameplayTag InWeaponTag) const;

	UFUNCTION(BlueprintCallable, Category = "WooSa|Combat")
	AWooSaWeapon* GetWooSaCurrentEquippedWeapon() const;

protected:
    virtual void OnHitTargetActor(AActor* HitActor) override;
};
