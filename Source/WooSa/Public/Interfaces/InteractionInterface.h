#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractionInterface.generated.h"

UINTERFACE(Blueprintable)
class WOOSA_API UInteractionInterface : public UInterface
{
    GENERATED_BODY()
};

class WOOSA_API IInteractionInterface
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "WooSa|Interaction")
    void Interact(AActor* Interactor);
};