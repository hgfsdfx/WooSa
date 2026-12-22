#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "WooSaGameInstance.generated.h"

UCLASS()
class WOOSA_API UWooSaGameInstance : public UGameInstance
{
    GENERATED_BODY()

public:
    void SetLastRestPoint(FName InMapName, const FTransform& InTransform);

    bool GetLastRestPoint(FName CurrentMapName,FTransform& OutTransform) const;

private:
    UPROPERTY(Transient)
    FName LastRestMapName = NAME_None;

    UPROPERTY(Transient)
    FTransform LastRestTransform = FTransform::Identity;

    UPROPERTY(Transient)
    bool bHasLastRestPoint = false;
};