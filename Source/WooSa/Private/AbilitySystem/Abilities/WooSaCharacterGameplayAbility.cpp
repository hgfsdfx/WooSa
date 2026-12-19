// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/WooSaCharacterGameplayAbility.h"
#include "Characters/WooSaCharacter.h"
#include "Controllers/WooSaController.h"

AWooSaCharacter* UWooSaCharacterGameplayAbility::GetWooSaCharacterFromActorInfo()
{   
    return CurrentActorInfo ? Cast<AWooSaCharacter>(CurrentActorInfo->AvatarActor.Get()) : nullptr;
}

AWooSaController* UWooSaCharacterGameplayAbility::GetWooSaControllerFromActorInfo()
{	
    return CurrentActorInfo ? Cast<AWooSaController>(CurrentActorInfo->PlayerController.Get()) : nullptr;
}

UWooSaCombatComponent* UWooSaCharacterGameplayAbility::GetWooSaCombatComponentFromActorInfo()
{
    AWooSaCharacter* Character = GetWooSaCharacterFromActorInfo();

    return IsValid(Character) ? Character->GetWooSaCombatComponent() : nullptr;
}
