#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/InteractionInterface.h"
#include "RestPoint.generated.h"

class AWooSaCharacter;
class UStaticMeshComponent;
class UArrowComponent;

UCLASS()
class WOOSA_API ARestPoint
    : public AActor, public IInteractionInterface
{
    GENERATED_BODY()

public:
    ARestPoint();

    virtual void Interact_Implementation(AActor* Interactor) override;

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WooSa|RestPoint")
    TObjectPtr<UStaticMeshComponent> RestPointMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "WooSa|RestPoint")
    TObjectPtr<UArrowComponent> RespawnPoint;

private:
    void Rest(AWooSaCharacter* Player);
};