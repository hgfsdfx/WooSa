#pragma once

#include "GameplayTagContainer.h"
#include "Engine/DataTable.h"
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
	UInputMappingContext* WeaponInputMappingContext = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (TitleProperty = "InputTag"))
	TArray<FWooSaAbilitySet> DefaultWeaponAbilities;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (TitleProperty = "InputTag"))
	TArray<FWooSaSkillAbilitySet> SkillWeaponAbilities;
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

// 플레이어 성장 및 재화 데이터
USTRUCT(BlueprintType)
struct FWooSaPlayerProgressData
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progress")
    int32 Gold = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progress")
    int32 CurrentExperience = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progress")
    int32 PlayerLevel = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Progress")
    int32 TaoPower = 0;
};

UENUM(BlueprintType)
enum class EWooSaUpgradeType : uint8
{
    AttackPower    UMETA(DisplayName = "Attack Power"),
    DefensePower   UMETA(DisplayName = "Defense Power"),
    MaxHealth      UMETA(DisplayName = "Max Health"),
    MaxTalismans   UMETA(DisplayName = "Max Talismans"),
    Skill          UMETA(DisplayName = "Skill")
};

USTRUCT(BlueprintType)
struct WOOSA_API FWooSaUpgradeData : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
    FText UpgradeName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade", meta = (MultiLine = "true"))
    FText UpgradeDescription;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
    EWooSaUpgradeType UpgradeType = EWooSaUpgradeType::Skill;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade", meta = (ClampMin = "1"))
    int32 MaxLevel = 1;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade", meta = (ClampMin = "1"))
    int32 TaoPowerCost = 1;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
    TArray<FName> RequiredUpgrades;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade")
    FName StatCurveRow = NAME_None;
};