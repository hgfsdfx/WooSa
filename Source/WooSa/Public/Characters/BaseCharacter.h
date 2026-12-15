// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "BaseCharacter.generated.h"

class UWooSaAbilitySystemComponent;
class UWooSaAttributeSet;
class UDataAsset_CharacterInitData;
class UWooSaGameplayAbility;

UCLASS()
class WOOSA_API ABaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ABaseCharacter();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const;

protected:
	virtual void PossessedBy(AController* NewController) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UWooSaAbilitySystemComponent* WooSaAbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	UWooSaAttributeSet* WooSaAttributeSet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharacterData")
	TSoftObjectPtr<UDataAsset_CharacterInitData> CharacterInitData;

	virtual void PostInitializeComponents() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Death")
	TSubclassOf<UWooSaGameplayAbility> DeathAbility;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharacterData")
	FGameplayTagContainer InitialGameplayTags;

public:
	FORCEINLINE UWooSaAbilitySystemComponent* GetWooSaAbilitySystemComponent() const {return WooSaAbilitySystemComponent;}

	FORCEINLINE UWooSaAttributeSet* GetWooSaAttributeSet() const {return WooSaAttributeSet;}
};