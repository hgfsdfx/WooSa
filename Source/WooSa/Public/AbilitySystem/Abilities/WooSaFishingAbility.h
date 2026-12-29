#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/WooSaCharacterGameplayAbility.h"
#include "WooSaFishingAbility.generated.h"


UCLASS()
class WOOSA_API UWooSaFishingAbility : public UWooSaCharacterGameplayAbility
{
    GENERATED_BODY()

public:
    UWooSaFishingAbility();
    bool bFishBitten = false;

    TWeakObjectPtr<class USceneComponent> FishingIndicator;

    void OnFishBite();

protected:
    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

    UPROPERTY(EditDefaultsOnly, Category = "Fishing")
    TSubclassOf<AActor> FishingRodClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Fishing")
    TObjectPtr<class UAnimMontage> FishingMontage;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Fishing")
    TObjectPtr<class UAnimMontage> FishingRodMontage;

    UFUNCTION(BlueprintImplementableEvent, Category = "Fishing")
    void OnFishingStarted();

    UPROPERTY(Transient)
    TObjectPtr<AActor> FishingRod;

    UPROPERTY(EditDefaultsOnly, Category = "Fishing")
    TMap<FName, TObjectPtr<class UDataTable>> FishTablesByVillage;
    
    UPROPERTY(Transient)
    TObjectPtr<UDataTable> ActiveFishDataTable;

    UPROPERTY(Transient)
    TMap<FString, int32> CaughtFish;

    UPROPERTY(EditDefaultsOnly, Category = "Fishing")
    TSubclassOf<class UWooSaFishingMinigame> FishingMinigameClass;

    UPROPERTY(Transient)
    TObjectPtr<class UWooSaFishingMinigame> FishingMinigame;

    void CatchFish();
    void FinishFishing(bool bSuccess);
    void CleanupFishing(class AWooSaCharacter* Character);
    bool bIsReeling = false;
};