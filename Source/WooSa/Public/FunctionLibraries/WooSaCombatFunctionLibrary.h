#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "WooSaCombatFunctionLibrary.generated.h"

class ABaseCharacter;
class UGameplayEffect;

UCLASS()
class WOOSA_API UWooSaCombatFunctionLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:

    UFUNCTION(BlueprintCallable, Category = "WooSa|Combat")
    static int32 ApplyAreaDamageToEnemies(ABaseCharacter* DamageSource, FVector Origin, float Radius, float DamageMultiplier, TSubclassOf<UGameplayEffect> DamageEffect);
};