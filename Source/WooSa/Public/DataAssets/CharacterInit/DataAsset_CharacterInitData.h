// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DataAsset_CharacterInitData.generated.h"

class UWooSaGameplayAbility;
class UWooSaAbilitySystemComponent;
class UGameplayEffect;

/**
 * 
 */
UCLASS()
class WOOSA_API UDataAsset_CharacterInitData : public UDataAsset
{
	GENERATED_BODY()

public:
	virtual void GiveToAbilitySystemComponent(UWooSaAbilitySystemComponent* InASCToGive,int32 ApplyLevel = 1);

protected:
	UPROPERTY(EditDefaultsOnly, Category = "InitData")
	TArray< TSubclassOf < UWooSaGameplayAbility > > ActivateOnGivenAbilities;

	UPROPERTY(EditDefaultsOnly, Category = "InitData")
	TArray< TSubclassOf < UWooSaGameplayAbility > > ReactiveAbilities;

	UPROPERTY(EditDefaultsOnly, Category = "InitData")
	TArray< TSubclassOf < UGameplayEffect > > InitGameplayEffects;

	void GrantAbilities(const TArray< TSubclassOf < UWooSaGameplayAbility > >& InAbilitiesToGive, UWooSaAbilitySystemComponent* InASCToGive,int32 ApplyLevel = 1);
	
};
