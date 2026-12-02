// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DataAssets/CharacterInit/DataAsset_CharacterInitData.h"
#include "WooSaTypes/WooSaStructTypes.h"
#include "DataAsset_WooSaInitData.generated.h"

/**
 * 
 */
UCLASS()
class WOOSA_API UDataAsset_WooSaInitData : public UDataAsset_CharacterInitData
{
	GENERATED_BODY()

public:
	virtual void GiveToAbilitySystemComponent(UWooSaAbilitySystemComponent* InASCToGive,int32 ApplyLevel = 1) override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "InitData", meta = (TitleProperty = "InputTag"))
	TArray<FWooSaAbilitySet> WooSaAbilitySets;
};
