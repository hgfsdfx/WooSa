// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/Weapons/WeaponBase.h"
#include "WooSaTypes/WooSaStructTypes.h"
#include "WooSaWeapon.generated.h"

/**
 * 
 */
UCLASS()
class WOOSA_API AWooSaWeapon : public AWeaponBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "WeaponData")
	FWooSaWeaponData WooSaWeaponData;
};
