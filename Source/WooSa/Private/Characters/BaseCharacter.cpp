// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/BaseCharacter.h"
#include "AbilitySystem/WooSaAbilitySystemComponent.h"
#include "AbilitySystem/WooSaAttributeSet.h"
#include "AbilitySystem/Abilities/WooSaGameplayAbility.h"
#include "Engine/World.h"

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

void ABaseCharacter::PostInitializeComponents()
{
    Super::PostInitializeComponents();

    if (!GetWorld() || !GetWorld()->IsGameWorld())
    {
        return;
    }

    if (!WooSaAbilitySystemComponent)
    {
        return;
    }

    if (!WooSaAbilitySystemComponent->GetAvatarActor())
    {
        WooSaAbilitySystemComponent->InitAbilityActorInfo(this, this);
    }

	if (!InitialGameplayTags.IsEmpty())
    {
        WooSaAbilitySystemComponent->AddLooseGameplayTags(InitialGameplayTags);
    }

    if (!HasAuthority() || !DeathAbility)
    {
        return;
    }

    if (WooSaAbilitySystemComponent->FindAbilitySpecFromClass(
        DeathAbility))
    {
        return;
    }

    FGameplayAbilitySpec DeathAbilitySpec(DeathAbility, 1, INDEX_NONE, this);

    WooSaAbilitySystemComponent->GiveAbility(DeathAbilitySpec);
}