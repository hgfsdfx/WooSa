// Fill out your copyright notice in the Description page of Project Settings.


#include "GameModes/BaseGameMode.h"
#include "GameInstance/WooSaGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

void ABaseGameMode::RestartPlayer(AController* NewPlayer)
{
    if (!IsValid(NewPlayer))
    {
        return;
    }

    if (NewPlayer->IsPlayerController() && !NewPlayer->GetPawn())
    {
        UWooSaGameInstance* GI = GetGameInstance<UWooSaGameInstance>();

        if (GI)
        {
            const FName CurrentMapName(*UGameplayStatics::GetCurrentLevelName(this, true));

            FTransform RespawnTransform;

            if (GI->GetLastRestPoint(CurrentMapName, RespawnTransform))
            {
                RestartPlayerAtTransform(NewPlayer, RespawnTransform);

                if (IsValid(NewPlayer->GetPawn()))
                {
                    return;
                }
            }
        }
    }

    Super::RestartPlayer(NewPlayer);
}
