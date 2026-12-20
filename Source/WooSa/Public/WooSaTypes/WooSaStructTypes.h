#pragma once

#include "GameplayTagContainer.h"
#include "Engine/DataTable.h"
#include "WooSaStructTypes.generated.h"

class UWooSaGameplayAbility;
class UInputMappingContext;

USTRUCT(BlueprintType)
struct FWooSaAbilitySet
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "InputTag"))
	FGameplayTag InputTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UWooSaGameplayAbility> AbilityToGrant;

	bool IsValid() const;
};

USTRUCT(BlueprintType)
struct FWooSaSkillAbilitySet : public FWooSaAbilitySet
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSoftObjectPtr<UMaterialInterface> SoftAbilityIconMaterial;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "Player.Cooldown"))
	FGameplayTag AbilityCooldownTag;
};

USTRUCT(BlueprintType)
struct FWooSaWeaponData
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UInputMappingContext* WeaponInputMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (TitleProperty = "InputTag"))
	TArray<FWooSaAbilitySet> DefaultWeaponAbilites;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (TitleProperty = "InputTag"))
	TArray<FWooSaSkillAbilitySet> SkillWeaponAbilites;
};

USTRUCT(BlueprintType)
struct FWooSaFishData : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FString FishName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FString Rarity;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    int32 Chance = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    int32 Price = 0;
};