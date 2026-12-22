#include "Interactables/RestPoint.h"
#include "Characters/WooSaCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Characters/EnemyCharacter.h"
#include "EngineUtils.h"
#include "Components/ArrowComponent.h"
#include "GameInstance/WooSaGameInstance.h"
#include "Kismet/GameplayStatics.h"

ARestPoint::ARestPoint()
{
    PrimaryActorTick.bCanEverTick = false;

    RestPointMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RestPointMesh"));

    SetRootComponent(RestPointMesh);
    RestPointMesh->SetCollisionProfileName(TEXT("BlockAll"));
    RestPointMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

    RespawnPoint = CreateDefaultSubobject<UArrowComponent>(TEXT("RespawnPoint"));
    RespawnPoint->SetupAttachment(RestPointMesh);
    RespawnPoint->SetRelativeLocation(FVector(150.f, 0.f, 100.f));

    RespawnPoint->SetHiddenInGame(true);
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

    if (UWooSaGameInstance* GI = GetGameInstance<UWooSaGameInstance>())
    {
        const FName CurrentMapName(*UGameplayStatics::GetCurrentLevelName(this, true));
        const FRotator SpawnRotation(0.f, RespawnPoint->GetComponentRotation().Yaw, 0.f);
        const FTransform SpawnTransform(SpawnRotation, RespawnPoint->GetComponentLocation(), FVector::OneVector);

        GI->SetLastRestPoint(CurrentMapName, SpawnTransform);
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