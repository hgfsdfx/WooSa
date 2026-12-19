#include "Interactables/RestPoint.h"
#include "Characters/WooSaCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Characters/EnemyCharacter.h"
#include "EngineUtils.h"

ARestPoint::ARestPoint()
{
    PrimaryActorTick.bCanEverTick = false;

    RestPointMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RestPointMesh"));

    SetRootComponent(RestPointMesh);
    RestPointMesh->SetCollisionProfileName(TEXT("BlockAll"));
    RestPointMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

void ARestPoint::Interact_Implementation(AActor* Interactor)
{
    AWooSaCharacter* Player = Cast<AWooSaCharacter>(Interactor);

    if (!IsValid(Player) || !Player->IsPlayerControlled())
    {
        return;
    }

    Rest(Player);
}

void ARestPoint::Rest(AWooSaCharacter* Player)
{
    if (!HasAuthority() || !IsValid(Player))
    {
        return;
    }

    if (!Player->RestoreAtRestPoint())
    {
        return;
    }

    for (TActorIterator<AEnemyCharacter> It(GetWorld()); It; ++It)
    {
        AEnemyCharacter* Enemy = *It;

        if (IsValid(Enemy))
        {
            Enemy->ResetEnemyAtRest();
        }
    }
}