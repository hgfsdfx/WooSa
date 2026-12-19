// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "PawnCombatComponent.generated.h"

class AWeaponBase;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WOOSA_API UPawnCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// 장착 능력이 생성한 무기를 저장한다.
	UFUNCTION(BlueprintCallable, Category = "WooSa|Combat")
	void RegisterSpawnedWeapon(FGameplayTag InWeaponTagToRegister, AWeaponBase* InWeapon);

	// 공격 등 다른 기능에서 현재 장착한 무기를 가져온다.
	UFUNCTION(BlueprintCallable, Category = "WooSa|Combat")
	AWeaponBase* GetCharacterCurrentEquippedWeapon() const;

	UPROPERTY(BlueprintReadWrite, Category = "WooSa|Combat")
	FGameplayTag CurrentEquippedWeaponTag;

	UFUNCTION(BlueprintCallable, Category = "WooSa|Combat")
	AWeaponBase* GetCharacterCarriedWeaponByTag(FGameplayTag InWeaponTagToGet) const;

	UFUNCTION(BlueprintCallable, Category = "WooSa|Combat")
    void ToggleWeaponCollision(bool bEnable);
	
private:
    UPROPERTY(Transient)
    TMap<FGameplayTag, TObjectPtr<AWeaponBase>> CharacterCarriedWeaponMap;

    TSet<TWeakObjectPtr<AActor>> HitActorsThisWindow;

protected:
    virtual void OnHitTargetActor(AActor* HitActor);

    bool TryRegisterHitTarget(AActor* Target);

    void SendMeleeHitEvent(AActor* Target) const;
};