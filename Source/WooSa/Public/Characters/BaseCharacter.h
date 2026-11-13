// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "BaseCharacter.generated.h"

class UWooSaAbilitySystemComponent;
class UWooSaAttributeSet;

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

public:
	FORCEINLINE UWooSaAbilitySystemComponent* GetWooSaAbilitySystemComponent() const {return WooSaAbilitySystemComponent;}

	FORCEINLINE UWooSaAttributeSet* GetWooSaAttributeSet() const {return WooSaAttributeSet;}
};