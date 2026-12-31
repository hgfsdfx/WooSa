#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "WooSaItemTypes.generated.h"

class UTexture2D;

UENUM(BlueprintType)
enum class EWooSaItemType : uint8
{
    Equipment  UMETA(DisplayName = "장비"),
    Consumable UMETA(DisplayName = "소비"),
    GatheredItems   UMETA(DisplayName = "채집물"),
    Fish       UMETA(DisplayName = "물고기"),
    Misc       UMETA(DisplayName = "기타")
};

UENUM(BlueprintType)
enum class EWooSaItemRarity : uint8
{
    Common    UMETA(DisplayName = "일반"),
    Rare      UMETA(DisplayName = "희귀"),
    Epic      UMETA(DisplayName = "영웅"),
    Legendary UMETA(DisplayName = "전설")
};


USTRUCT(BlueprintType)
struct WOOSA_API FWooSaItemData : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
    FText ItemName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
    EWooSaItemType ItemType = EWooSaItemType::Misc;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
    EWooSaItemRarity Rarity = EWooSaItemRarity::Common;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item", meta = (MultiLine = "true"))
    FText Description;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item", meta = (MultiLine = "true"))
    FText EffectDescription;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|UI")
    TSoftObjectPtr<UTexture2D> Icon;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item|UI")
    TSoftObjectPtr<UTexture2D> PreviewImage;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item", meta = (ClampMin = "0"))
    int32 Price = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item", meta = (ClampMin = "1", ClampMax = "999"))
    int32 MaxStack = 999;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
    bool bCanUse = false;

    TSoftObjectPtr<UTexture2D> GetPreviewImageOrIcon() const
    {
        return PreviewImage.IsNull() ? Icon : PreviewImage;
    }
};


USTRUCT(BlueprintType)
struct WOOSA_API FWooSaInventorySlot
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Inventory")
    FName ItemID = NAME_None;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Inventory")
    int32 Quantity = 0;

    bool IsValid() const
    {
        return !ItemID.IsNone() && Quantity > 0;
    }
};
