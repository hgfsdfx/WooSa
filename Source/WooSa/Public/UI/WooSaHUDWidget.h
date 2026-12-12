// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "WooSaHUDWidget.generated.h"

class APawn;
class UAbilitySystemComponent;
class AWooSaWeapon;
struct FOnAttributeChangeData;

UCLASS()
class WOOSA_API UWooSaHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;

    UFUNCTION(BlueprintImplementableEvent, Category = "WooSa|HUD")
    void UpdateHealth(float CurrentHealth, float MaxHealth);

    UFUNCTION(BlueprintImplementableEvent, Category = "WooSa|HUD")
    void UpdateTalismans(int32 CurrentTalismans);

    UFUNCTION(BlueprintPure, Category = "WooSa|HUD")
    AWooSaWeapon* GetHUDWeapon() const;

    UFUNCTION(BlueprintPure, Category = "WooSa|HUD")
    float GetSkillCooldownRemaining(FGameplayTag CooldownTag) const;

private:
    UFUNCTION()
    void HandlePossessedPawnChanged(APawn* OldPawn, APawn* NewPawn);

    void BindToPawn(APawn* Pawn);
    void UnbindAttributes();
    void RefreshHealth();
    void HandleHealthChanged(const FOnAttributeChangeData& Data);
    void HandleTalismansChanged(const FOnAttributeChangeData& Data);

    TWeakObjectPtr<UAbilitySystemComponent> BoundASC;
};
