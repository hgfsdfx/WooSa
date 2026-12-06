// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/EnemyGameplayAbility.h"
#include "Characters/EnemyCharacter.h"

AEnemyCharacter* UEnemyGameplayAbility::GetEnemyCharacterFromActorInfo()
{
	return CurrentActorInfo ? Cast<AEnemyCharacter>(CurrentActorInfo->AvatarActor.Get()) : nullptr;
}

UEnemyCombatComponent* UEnemyGameplayAbility::GetEnemyCombatComponentFromActorInfo()
{
	AEnemyCharacter* Enemy = GetEnemyCharacterFromActorInfo();
	return IsValid(Enemy) ? Enemy->GetEnemyCombatComponent() : nullptr;
}
