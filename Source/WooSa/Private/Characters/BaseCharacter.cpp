// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/BaseCharacter.h"
#include "AbilitySystem/WooSaAbilitySystemComponent.h"
#include "AbilitySystem/WooSaAttributeSet.h"

ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	WooSaAbilitySystemComponent = CreateDefaultSubobject<UWooSaAbilitySystemComponent>(TEXT("WooSaAbilitySystemComponent"));

	WooSaAttributeSet = CreateDefaultSubobject<UWooSaAttributeSet>(TEXT("WooSaAttributeSet"));
}

UAbilitySystemComponent* ABaseCharacter::GetAbilitySystemComponent() const
{
	return GetWooSaAbilitySystemComponent();
}

void ABaseCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (WooSaAbilitySystemComponent)
	{
		WooSaAbilitySystemComponent->InitAbilityActorInfo(this,this);
	}
}

