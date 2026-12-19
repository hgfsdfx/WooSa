// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/WooSaGameplayAbility.h"
#include "AbilitySystem/WooSaAbilitySystemComponent.h"
#include "Components/Combat/PawnCombatComponent.h"

void UWooSaGameplayAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);

	if (AbilityActivationPolicy == EWooSaAbilityActivationPolicy::OnGiven)
	{
		if (ActorInfo && !Spec.IsActive())
		{
			ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle);
		}
	}
}

void UWooSaGameplayAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);

	if (AbilityActivationPolicy == EWooSaAbilityActivationPolicy::OnGiven)
	{
		if (ActorInfo)
		{
			ActorInfo->AbilitySystemComponent->ClearAbility(Handle);
		}
	}
}

UPawnCombatComponent* UWooSaGameplayAbility::GetPawnCombatComponentFromActorInfo() const
{	
	AActor* Avatar = CurrentActorInfo ? CurrentActorInfo->AvatarActor.Get() : nullptr;

    return IsValid(Avatar) ? Avatar->FindComponentByClass<UPawnCombatComponent>() : nullptr;
}

UWooSaAbilitySystemComponent* UWooSaGameplayAbility::GetWooSaAbilitySystemComponentFromActorInfo() const
{
 	return CurrentActorInfo ? Cast<UWooSaAbilitySystemComponent>(CurrentActorInfo->AbilitySystemComponent.Get()) : nullptr;
}
