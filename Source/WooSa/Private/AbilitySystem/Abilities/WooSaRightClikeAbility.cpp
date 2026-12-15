#include "AbilitySystem/Abilities/WooSaRightClikeAbility.h"
#include "Characters/BaseCharacter.h"
#include "Characters/WooSaCharacter.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/WooSaAttributeSet.h"
#include "WooSaGameplayTags.h"

ABaseCharacter* UWooSaRightClikeAbility::TrySpawnScarecrowInFront()
{
    AWooSaCharacter* Player = GetWooSaCharacterFromActorInfo();

    if (!IsValid(Player) || !ScarecrowClass || SpawnDistance <= 0.f)
    {
        return nullptr;
    }

    UWorld* World = Player->GetWorld();
    UCharacterMovementComponent* Movement = Player->GetCharacterMovement();

    if (!World || !Movement->IsMovingOnGround())
    {
        return nullptr;
    }

    const UCapsuleComponent* PlayerCapsule = Player->GetCapsuleComponent();
    const ABaseCharacter* ScarecrowDefaults = ScarecrowClass.GetDefaultObject();
    const UCapsuleComponent* ScarecrowCapsule = ScarecrowDefaults->GetCapsuleComponent();

    const float PlayerRadius = PlayerCapsule->GetScaledCapsuleRadius();
    const float PlayerHalfHeight = PlayerCapsule->GetScaledCapsuleHalfHeight();
    const float ScarecrowRadius = ScarecrowCapsule->GetScaledCapsuleRadius();
    const float ScarecrowHalfHeight = ScarecrowCapsule->GetScaledCapsuleHalfHeight();

    const FVector Up = FVector::UpVector;
    const FVector PlayerCenter = PlayerCapsule->GetComponentLocation();
    const FVector PlayerFeet = PlayerCenter - Up * PlayerHalfHeight;
    const FVector Forward = Player->GetActorForwardVector().GetSafeNormal2D();
    const FVector CandidateFeet = PlayerFeet + Forward * SpawnDistance;

    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(Player);

    const FName PlayerProfile = PlayerCapsule->GetCollisionProfileName();

    // 1. 정면까지 가는 사이에 벽이나 장애물이 있는지 확인한다.
    // 바닥을 긁지 않도록 캐릭터 중심 높이에서 검사한다.
    FHitResult ObstacleHit;
    const bool bFrontBlocked = World->SweepSingleByProfile(
        ObstacleHit,
        PlayerCenter,
        PlayerCenter + Forward * SpawnDistance,
        FQuat::Identity,
        PlayerProfile,
        FCollisionShape::MakeSphere(ScarecrowRadius),
        QueryParams);

    if (bFrontBlocked)
    {
        return nullptr;
    }

    // 2. 후보 지점 아래에 플레이어가 걸을 수 있는 바닥이 있는지 확인한다.
    constexpr float MaxFloorHeightDifference = 50.f;
    const FVector TraceStart = CandidateFeet + Up * MaxFloorHeightDifference;
    const FVector TraceEnd = CandidateFeet - Up * MaxFloorHeightDifference;

    FHitResult FloorHit;
    const bool bFoundFloor = World->LineTraceSingleByProfile(
        FloorHit,
        TraceStart,
        TraceEnd,
        PlayerProfile,
        QueryParams);

    if (!bFoundFloor || FloorHit.bStartPenetrating || !Movement->IsWalkable(FloorHit))
    {
        return nullptr;
    }

    // 3. 나중에 플레이어가 돌아올 수 있는 공간인지 확인한다.
    constexpr float FloorClearance = 2.f;
    const FVector RecallCenter = FloorHit.ImpactPoint + Up * (PlayerHalfHeight + FloorClearance);

    const FCollisionShape PlayerShape =
        FCollisionShape::MakeCapsule(PlayerRadius, PlayerHalfHeight);

    if (World->OverlapBlockingTestByProfile(
        RecallCenter, FQuat::Identity, PlayerProfile, PlayerShape, QueryParams))
    {
        return nullptr;
    }

    // 4. 허수아비 자신의 캡슐 크기에 맞춰 정면 한 곳에만 생성한다.
    const FVector SpawnLocation = FloorHit.ImpactPoint + Up * (ScarecrowHalfHeight + FloorClearance);

    const FRotator SpawnRotation(0.f, Player->GetActorRotation().Yaw, 0.f);

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = Player;
    SpawnParams.Instigator = Player;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding;

    ABaseCharacter* Scarecrow = World->SpawnActor<ABaseCharacter>(ScarecrowClass,SpawnLocation,SpawnRotation,SpawnParams);

    if (!IsValid(Scarecrow))
    {
        return nullptr;
    }

    UAbilitySystemComponent* ScarecrowASC = Scarecrow->GetAbilitySystemComponent();

    if (ScarecrowASC)
    {
        ScarecrowASC->SetNumericAttributeBase(UWooSaAttributeSet::GetMaxHealthAttribute(), 1.f);
        ScarecrowASC->SetNumericAttributeBase(UWooSaAttributeSet::GetCurrentHealthAttribute(), 1.f);
        ScarecrowASC->SetNumericAttributeBase(UWooSaAttributeSet::GetDefensePowerAttribute(), 1.f);
    }

    return Scarecrow;
}

bool UWooSaRightClikeAbility::TryRecallToScarecrow(ABaseCharacter* Scarecrow)
{
    AWooSaCharacter* Player = GetWooSaCharacterFromActorInfo();

    if (!IsValid(Player) || !IsValid(Scarecrow) || Scarecrow->GetInstigator() != Player)
    {
        return false;
    }

    UWorld* World = Player->GetWorld();
    if (!World)
    {
        return false;
    }

    const UCapsuleComponent* PlayerCapsule = Player->GetCapsuleComponent();
    const UCapsuleComponent* ScarecrowCapsule = Scarecrow->GetCapsuleComponent();

    const float PlayerHalfHeight = PlayerCapsule->GetScaledCapsuleHalfHeight();
    const float ScarecrowHalfHeight = ScarecrowCapsule->GetScaledCapsuleHalfHeight();

    // 허수아비와 플레이어의 발 높이가 같아지도록 캡슐 중심 차이를 보정한다.
    const FVector Destination = ScarecrowCapsule->GetComponentLocation()
        + FVector::UpVector * (PlayerHalfHeight - ScarecrowHalfHeight);

    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(Player);
    QueryParams.AddIgnoredActor(Scarecrow);

    const FCollisionShape PlayerShape = FCollisionShape::MakeCapsule(
        PlayerCapsule->GetScaledCapsuleRadius(),
        PlayerHalfHeight);

    // 설치 이후 몬스터나 장애물이 자리를 차지했다면 허수아비를 유지한다.
    if (World->OverlapBlockingTestByProfile(
        Destination,
        FQuat::Identity,
        PlayerCapsule->GetCollisionProfileName(),
        PlayerShape,
        QueryParams))
    {
        return false;
    }

    // 바로 위에서 목적지를 검사했다. 엔진이 옆 빈자리로 보정하지 않도록
    // 검사한 정확한 위치로 이동한다. 경로 중간의 벽은 복귀를 막지 않는다.
    const bool bTeleported = Player->TeleportTo(Destination, Player->GetActorRotation(), false, true);

    if (!bTeleported)
    {
        return false;
    }

    // 플레이어 BP에 연결한 OnDestroyed가 여기서 30초 쿨타임을 시작한다.
    Scarecrow->Destroy();
    return true;
}