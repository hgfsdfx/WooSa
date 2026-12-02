// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/WooSaCharacterGameplayAbility.h"
#include "Characters/WooSaCharacter.h"
#include "Controllers/WooSaController.h"

AWooSaCharacter* UWooSaCharacterGameplayAbility::GetWooSaCharacterFromActorInfo()
{   
	if (!CachedWooSaCharacter.IsValid())
	{
		CachedWooSaCharacter = Cast<AWooSaCharacter>(CurrentActorInfo->AvatarActor);
	}
   
    return CachedWooSaCharacter.IsValid()? CachedWooSaCharacter.Get() : nullptr;
}

AWooSaController* UWooSaCharacterGameplayAbility::GetWooSaControllerFromActorInfo()
{	
	if (!CachedWooSaController.IsValid())
	{
		CachedWooSaController = Cast<AWooSaController>(CurrentActorInfo->PlayerController);
	}

	return CachedWooSaController.IsValid()? CachedWooSaController.Get() : nullptr;
}

UWooSaCombatComponent* UWooSaCharacterGameplayAbility::GetWooSaCombatComponentFromActorInfo()
{
	return GetWooSaCharacterFromActorInfo()->GetWooSaCombatComponent();
}
