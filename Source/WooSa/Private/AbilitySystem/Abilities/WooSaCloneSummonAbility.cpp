// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/WooSaCloneSummonAbility.h"

#include "Characters/BaseCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "NavigationSystem.h"
#include "AbilitySystemComponent.h"
#include "WooSaGameplayTags.h"

TArray<ABaseCharacter*> UWooSaCloneSummonAbility::SpawnClones(TSubclassOf<ABaseCharacter> CloneClass,int32 NumToSpawn,float SpawnRadius)
{
    TArray<ABaseCharacter*> SpawnedClones;

    ACharacter* Caster = Cast<ACharacter>(GetAvatarActorFromActorInfo());
    const ABaseCharacter* CloneDefaults = CloneClass.GetDefaultObject();

    if (!IsValid(Caster) || !CloneDefaults || NumToSpawn <= 0 || SpawnRadius <= 0.f)
    {
        return SpawnedClones;
    }

    UWorld* World = Caster->GetWorld();
    UNavigationSystemV1* NavSystem = UNavigationSystemV1::GetCurrent(World);

    FNavLocation NavOrigin;
    if (!NavSystem || !NavSystem->ProjectPointToNavigation(Caster->GetNavAgentLocation(), NavOrigin))
    {
        return SpawnedClones;
    }

    const float CapsuleHalfHeight = CloneDefaults->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    const FRotator SpawnRotation(0.f, Caster->GetActorRotation().Yaw, 0.f);

    FCollisionQueryParams FloorQuery;
    FloorQuery.AddIgnoredActor(Caster);

    FCollisionObjectQueryParams FloorObjects;
    FloorObjects.AddObjectTypesToQuery(ECC_WorldStatic);
    FloorObjects.AddObjectTypesToQuery(ECC_WorldDynamic);

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = Caster;
    SpawnParams.Instigator = Caster;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding;

    const int32 MaxAttempts = NumToSpawn * 5;
    for (int32 Attempt = 0; Attempt < MaxAttempts && SpawnedClones.Num() < NumToSpawn; ++Attempt)
    {
        FNavLocation Candidate;
        if (!NavSystem->GetRandomReachablePointInRadius(
            NavOrigin.Location, SpawnRadius, Candidate))
        {
            continue;
        }

        const FVector TraceStart = Candidate.Location + FVector(0.f, 0.f, 60.f);
        const FVector TraceEnd = Candidate.Location - FVector(0.f, 0.f, 100.f);
        FHitResult FloorHit;

        if (!World->LineTraceSingleByObjectType(
            FloorHit, TraceStart, TraceEnd, FloorObjects, FloorQuery))
        {
            continue;
        }

        const FVector SpawnLocation = FloorHit.ImpactPoint + FVector(0.f, 0.f, CapsuleHalfHeight + 2.f);

        ABaseCharacter* Clone = World->SpawnActor<ABaseCharacter>(CloneClass, SpawnLocation, SpawnRotation, SpawnParams);

        if (IsValid(Clone))
        {
            UAbilitySystemComponent* CloneASC = Clone->GetAbilitySystemComponent();

            if (CloneASC)
            {
                CloneASC->AddLooseGameplayTag(WooSaGameplayTags::Player_Summon_Clone);
            }
        }
    }

    return SpawnedClones;
}