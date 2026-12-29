#include "AbilitySystem/Abilities/WooSaFishingAbility.h"
#include "Characters/WooSaCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "Components/Combat/WooSaCombatComponent.h"
#include "Items/Weapons/WooSaWeapon.h"
#include "CableComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "WooSaTypes/WooSaStructTypes.h"
#include "Engine/Engine.h"
#include "Engine/DataTable.h"
#include "TimerManager.h"
#include "Components/SceneComponent.h"
#include "WooSaGameplayTags.h"
#include "AbilitySystemComponent.h"
#include "UI/WooSaFishingMinigame.h"
#include "GameFramework/PlayerController.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimInstance.h"

UWooSaFishingAbility::UWooSaFishingAbility()
{
    InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UWooSaFishingAbility::ActivateAbility(
    const FGameplayAbilitySpecHandle Handle,
    const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo,
    const FGameplayEventData* TriggerEventData)
{
    if (bIsReeling)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
        return;
    }
    AWooSaCharacter* Character = GetWooSaCharacterFromActorInfo();
    if (Character && IsValid(FishingRod))
    {
        if (!bFishBitten)
        {
            EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
            return;
        }

        if (!FishingMinigame)
        {
            APlayerController* PC = Character->GetController<APlayerController>();

            if (PC && FishingMinigameClass)
            {
                FishingMinigame = CreateWidget<UWooSaFishingMinigame>(
                    PC, FishingMinigameClass);

                if (FishingMinigame)
                {
                    FishingMinigame->OnMinigameFinished.BindUObject(
                    this, &UWooSaFishingAbility::FinishFishing);
                    
                    FishingMinigame->AddToViewport(100);

                    if (FishingIndicator.IsValid())
                    {
                        FishingIndicator->SetVisibility(false);
                    }
                }
            }

            EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
            return;
        }

        FishingMinigame->FireHook();


        EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
        return;
    }

    FHitResult Hit;

    if (!Character || !FishingRodClass || !Character->FindFishingWater(Hit))
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    const AActor* Water = Hit.GetActor();
    UDataTable* SelectedTable = nullptr;
    int32 MatchCount = 0;

    for (const auto& Entry : FishTablesByVillage)
    {
        if (Entry.Key != TEXT("FishingWater") && Water->ActorHasTag(Entry.Key))
        {
            SelectedTable = Entry.Value.Get();
            ++MatchCount;
        }
    }

    if (MatchCount != 1 || !IsValid(SelectedTable) || SelectedTable->GetRowStruct() != FWooSaFishData::StaticStruct())
    {
        UE_LOG(LogTemp, Warning, TEXT("마을 데이터 설정 오류"));

        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    FishingRod = Character->GetWorld()->SpawnActor<AActor>(FishingRodClass); 
    
    if (FishingRod)
    {
        if (!FishingRod->AttachToComponent(Character->GetMesh(),
            FAttachmentTransformRules::SnapToTargetIncludingScale,
            NAME_None))
        {
            FishingRod->Destroy();
            FishingRod = nullptr;
        }
    }

    if (IsValid(FishingRod))
    {
        ActiveFishDataTable = SelectedTable;
        Character->GetCharacterMovement()->StopMovementImmediately();
        Character->GetCharacterMovement()->DisableMovement();
        Character->GetAbilitySystemComponent()->AddLooseGameplayTag(
        WooSaGameplayTags::Player_Status_Fishing);
        OnFishingStarted();

        USkeletalMeshComponent* RodMesh =
        FishingRod->FindComponentByClass<USkeletalMeshComponent>();

        if (RodMesh && FishingMontage && FishingRodMontage)
        {
            UAnimInstance* CharacterAnimInstance =
                Character->GetMesh()->GetAnimInstance();

            UAnimInstance* RodAnimInstance =
                RodMesh->GetAnimInstance();

            if (CharacterAnimInstance && RodAnimInstance &&
                CharacterAnimInstance->Montage_IsPlaying(FishingMontage))
            {
                const float PlayResult =
                    RodAnimInstance->Montage_Play(
                        FishingRodMontage,
                        1.f);

                if (PlayResult > 0.f)
                {
                    RodAnimInstance->MontageSync_Follow(FishingRodMontage, CharacterAnimInstance, FishingMontage);
                }
            }
        }
        
        AWooSaWeapon* Weapon =
            Character->GetWooSaCombatComponent()->GetWooSaCurrentEquippedWeapon();

        UCableComponent* FishingLine =
        FishingRod->FindComponentByClass<UCableComponent>();

        if (FishingLine && Hit.GetComponent())
        {
            FishingLine->SetAbsolute(false, false, true);
            FishingLine->SetWorldScale3D(FVector::OneVector);

            FishingLine->SetAttachEndToComponent(Hit.GetComponent());
            FVector WaterLocation = Hit.ImpactPoint + Character->GetActorForwardVector() * 100.f;

            WaterLocation.Z = 0.f;
            FishingLine->EndLocation =
                Hit.GetComponent()->GetComponentTransform()
                .InverseTransformPosition(WaterLocation);

            FishingLine->CableLength =
                FVector::Distance(FishingLine->GetComponentLocation(), WaterLocation);
        }

        if (IsValid(Weapon))
        {
            Weapon->SetActorHiddenInGame(true);
        }

        bFishBitten = false;

        const auto Indicators = Character->GetComponentsByTag(
            USceneComponent::StaticClass(),
            TEXT("FishingIndicator"));
        if (!Indicators.IsEmpty())
        {
            FishingIndicator = Cast<USceneComponent>(Indicators[0]);
            FishingIndicator->SetVisibility(false);
        }

        FTimerHandle BiteTimer;

        Character->GetWorld()->GetTimerManager().SetTimer(BiteTimer, FTimerDelegate::CreateWeakLambda(Character, [WeakAbility = TWeakObjectPtr<UWooSaFishingAbility>(this)]()
        {
            if (WeakAbility.IsValid())
            {
                WeakAbility->OnFishBite();
            }
        }),
        2.23f + FMath::FRandRange(2.f, 7.f), false);

    }

    EndAbility(Handle, ActorInfo, ActivationInfo, true, !IsValid(FishingRod));
}

void UWooSaFishingAbility::CatchFish()
{
    if (!IsValid(ActiveFishDataTable))
    {
        return;
    }

    TArray<FWooSaFishData*> FishList;

    ActiveFishDataTable->GetAllRows<FWooSaFishData>(TEXT("Fishing"), FishList);

    int32 TotalChance = 0;

    for (const FWooSaFishData* Fish : FishList)
    {
        TotalChance += FMath::Max(0, Fish->Chance);
    }

    if (TotalChance <= 0)
    {
        return;
    }

    const int32 RandomValue = FMath::RandRange(1, TotalChance);

    int32 CurrentChance = 0;

    for (const FWooSaFishData* Fish : FishList)
    {
        CurrentChance += FMath::Max(0, Fish->Chance);

        if (RandomValue <= CurrentChance)
        {
            CaughtFish.FindOrAdd(Fish->FishName)++;

            GEngine->AddOnScreenDebugMessage(
                -1, 3.0f, FColor::Green,
                FString::Printf(
                    TEXT("[%s] %s 획득!"),
                    *Fish->Rarity,
                    *Fish->FishName));

            return;
        }
    }
}

void UWooSaFishingAbility::OnFishBite()
{
    if (!IsValid(FishingRod))
    {
        return;
    }

    bFishBitten = true;

    AWooSaCharacter* Character = Cast<AWooSaCharacter> (FishingRod->GetAttachParentActor());

    if (Character && FishingMontage)
    {
        UAnimInstance* AnimInstance =
            Character->GetMesh()->GetAnimInstance();

        if (AnimInstance &&
            AnimInstance->Montage_IsPlaying(FishingMontage) &&
            FishingMontage->GetSectionIndex(TEXT("Bite")) != INDEX_NONE)
        {
            AnimInstance->Montage_JumpToSection(
                TEXT("Bite"),
                FishingMontage);
        }
    }

    if (FishingIndicator.IsValid())
    {
        FishingIndicator->SetVisibility(true);
    }
}

void UWooSaFishingAbility::FinishFishing(bool bSuccess)
{
    AWooSaCharacter* Character = FishingMinigame ? Cast<AWooSaCharacter>(FishingMinigame->GetOwningPlayerPawn()) : nullptr;

    if (bSuccess)
    {
        CatchFish();
    }

    if (FishingMinigame)
    {
        FishingMinigame->RemoveFromParent();
        FishingMinigame = nullptr;
    }

    bFishBitten = false;

    if (FishingIndicator.IsValid())
    {
        FishingIndicator->SetVisibility(false);
    }

    if (Character && FishingMontage)
    {
        UAnimInstance* AnimInstance = Character->GetMesh()->GetAnimInstance();

        if (AnimInstance && AnimInstance->Montage_IsPlaying(FishingMontage) && FishingMontage->GetSectionIndex(TEXT("Reel")) != INDEX_NONE)
        {
            bIsReeling = true;
            TWeakObjectPtr<AWooSaCharacter> WeakCharacter = Character;
            FOnMontageBlendingOutStarted BlendOutDelegate;

            BlendOutDelegate.BindWeakLambda(this,[this](UAnimMontage* Montage, bool bInterrupted)
            {
                 if (IsValid(FishingRod))
                 {
                    FishingRod->SetActorHiddenInGame(true);
                 }
            });

            AnimInstance->Montage_SetBlendingOutDelegate(BlendOutDelegate, FishingMontage);
            FOnMontageEnded EndDelegate;

            EndDelegate.BindWeakLambda(this, [this, WeakCharacter](UAnimMontage* Montage, bool bInterrupted) {CleanupFishing(WeakCharacter.Get());});
            AnimInstance->Montage_SetEndDelegate(EndDelegate, FishingMontage);
            AnimInstance->Montage_JumpToSection(TEXT("Reel"), FishingMontage);

            return;
        }
    }

    CleanupFishing(Character);
}

void UWooSaFishingAbility::CleanupFishing(AWooSaCharacter* Character)
{
    ActiveFishDataTable = nullptr;
    bIsReeling = false;

    if (IsValid(FishingRod))
    {
        FishingRod->Destroy();
        FishingRod = nullptr;
    }

    if (Character)
    {
        Character->GetCharacterMovement()->SetMovementMode(MOVE_Walking);

        Character->GetAbilitySystemComponent()->RemoveLooseGameplayTag(WooSaGameplayTags::Player_Status_Fishing);

        AWooSaWeapon* Weapon = Character->GetWooSaCombatComponent() ->GetWooSaCurrentEquippedWeapon();

        if (IsValid(Weapon))
        {
            Weapon->SetActorHiddenInGame(false);
        }
    }
}