#include "Components/Targeting/TargetLockComponent.h"
#include "Characters/WooSaCharacter.h"
#include "Characters/EnemyCharacter.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AbilitySystemComponent.h"
#include "WooSaGameplayTags.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Engine/World.h"

UTargetLockComponent::UTargetLockComponent()
{
    PrimaryComponentTick.bCanEverTick = true;

    PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UTargetLockComponent::BeginPlay()
{
    Super::BeginPlay();

    OwnerCharacter = Cast<AWooSaCharacter>(GetOwner());
}

void UTargetLockComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    UnlockTarget();

    Super::EndPlay(EndPlayReason);
}

APlayerController* UTargetLockComponent::GetPlayerController() const
{
    if (!IsValid(OwnerCharacter))
    {
        return nullptr;
    }

    return Cast<APlayerController>(OwnerCharacter->GetController());
}

AEnemyCharacter* UTargetLockComponent::GetCurrentTarget() const
{
    return CurrentTarget.Get();
}

FVector UTargetLockComponent::GetCurrentTargetLocation() const
{
    AEnemyCharacter* Target = CurrentTarget.Get();

    if (!IsValid(Target))
    {
        return FVector::ZeroVector;
    }

    return Target->GetActorLocation() + FVector(0.f, 0.f, TargetHeightOffset);
}

bool UTargetLockComponent::IsTargetLocked() const
{
    return CurrentTarget.IsValid();
}

bool UTargetLockComponent::IsValidTarget(AEnemyCharacter* Enemy, float Range) const
{
    if (!IsValid(OwnerCharacter) || !IsValid(Enemy))
    {
        return false;
    }

    if (!Enemy->IsEnemyDataReady() || Enemy->IsHidden())
    {
        return false;
    }

    const float DistanceSquared = FVector::DistSquared(OwnerCharacter->GetActorLocation(),Enemy->GetActorLocation());
    if (DistanceSquared > FMath::Square(Range))
    {
        return false;
    }

    UAbilitySystemComponent* EnemyASC = Enemy->GetAbilitySystemComponent();
    if (!IsValid(EnemyASC))
    {
        return false;
    }

    if (EnemyASC->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Dead))
    {
        return false;
    }

    return true;
}

void UTargetLockComponent::GetNearbyEnemies(TArray<AEnemyCharacter*>& OutEnemies) const
{
    OutEnemies.Reset();

    if (!IsValid(OwnerCharacter))
    {
        return;
    }

    TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;

    ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));

    TArray<AActor*> IgnoreActors;
    IgnoreActors.Add(OwnerCharacter);

    TArray<AActor*> OverlapActors;

    UKismetSystemLibrary::SphereOverlapActors(
        this,
        OwnerCharacter->GetActorLocation(),
        LockRange,
        ObjectTypes,
        AEnemyCharacter::StaticClass(),
        IgnoreActors,
        OverlapActors
    );

    for (AActor* Actor : OverlapActors)
    {
        AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(Actor);

        if (IsValidTarget(Enemy, LockRange))
        {
            OutEnemies.Add(Enemy);
        }
    }
}

bool UTargetLockComponent::HasLineOfSight(AEnemyCharacter* Enemy) const
{
    APlayerController* PC = GetPlayerController();

    if (!PC || !IsValid(Enemy))
    {
        return false;
    }

    FVector CameraLocation;
    FRotator CameraRotation;

    PC->GetPlayerViewPoint(CameraLocation, CameraRotation);

    const FVector TargetLocation = Enemy->GetActorLocation() + FVector(0.f, 0.f, TargetHeightOffset);

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(OwnerCharacter);
    Params.AddIgnoredActor(Enemy);

    TArray<AActor*> AttachedActors;
    OwnerCharacter->GetAttachedActors(AttachedActors);

    Params.AddIgnoredActors(AttachedActors);

    FHitResult Hit;

    const bool bBlocked = GetWorld()->LineTraceSingleByChannel(Hit, CameraLocation, TargetLocation, ECC_Visibility, Params);
    return !bBlocked;
}

bool UTargetLockComponent::GetTargetScreenPosition(AEnemyCharacter* Enemy, FVector2D& OutPosition) const
{
    APlayerController* PC = GetPlayerController();

    if (!PC || !IsValid(Enemy))
    {
        return false;
    }

    const FVector TargetLocation = Enemy->GetActorLocation() + FVector(0.f, 0.f, TargetHeightOffset);

    if (!PC->ProjectWorldLocationToScreen(TargetLocation, OutPosition, true))
    {
        return false;
    }

    int32 ScreenWidth;
    int32 ScreenHeight;

    PC->GetViewportSize(ScreenWidth, ScreenHeight);

    return OutPosition.X >= 0.f && OutPosition.X <= ScreenWidth && OutPosition.Y >= 0.f && OutPosition.Y <= ScreenHeight;
}

AEnemyCharacter* UTargetLockComponent::FindBestTarget() const
{
    APlayerController* PC = GetPlayerController();

    if (!PC)
    {
        return nullptr;
    }

    TArray<AEnemyCharacter*> Enemies;
    GetNearbyEnemies(Enemies);

    int32 Width;
    int32 Height;

    PC->GetViewportSize(Width, Height);

    if (Width <= 0 || Height <= 0)
    {
        return nullptr;
    }

    const FVector2D ScreenCenter(Width * 0.5f, Height * 0.5f);

    AEnemyCharacter* BestTarget = nullptr;

    float BestScore = TNumericLimits<float>::Max();

    for (AEnemyCharacter* Enemy : Enemies)
    {
        FVector2D ScreenPosition;

        if (!GetTargetScreenPosition(Enemy, ScreenPosition))
        {
            continue;
        }

        if (!HasLineOfSight(Enemy))
        {
            continue;
        }

        const float ScreenDistance = FVector2D::Distance(ScreenCenter, ScreenPosition) / ScreenCenter.Size();

        const float WorldDistance = OwnerCharacter->GetDistanceTo(Enemy) / FMath::Max(LockRange, 1.f);

        const float Score = ScreenDistance * 0.8f + WorldDistance * 0.2f;

        if (Score < BestScore)
        {
            BestScore = Score;
            BestTarget = Enemy;
        }
    }

    return BestTarget;
}

void UTargetLockComponent::ToggleTargetLock()
{
    if (!IsValid(OwnerCharacter) || !OwnerCharacter->IsLocallyControlled() || !GetPlayerController())
    {
        return;
    }

    if (IsTargetLocked())
    {
        UnlockTarget();
        return;
    }

    UAbilitySystemComponent* ASC = OwnerCharacter->GetAbilitySystemComponent();
    if (!ASC || ASC->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Dead) ||
        ASC->HasMatchingGameplayTag(WooSaGameplayTags::Player_Status_Fishing))
    {
        return;
    }

    AEnemyCharacter* Target = FindBestTarget();
    if (Target)
    {
        SetTarget(Target);
    }
}

void UTargetLockComponent::SetTarget(AEnemyCharacter* NewTarget)
{
	if (!IsValid(NewTarget) || !IsValid(OwnerCharacter))
    {
        return;
    }

    if (CurrentTarget.IsValid())
    {
        CurrentTarget->SetTargetLockMarkerVisible(false);
    }

    UCharacterMovementComponent* Movement = OwnerCharacter->GetCharacterMovement();

    if (!bRotationSettingsSaved)
    {
        bSavedOrientRotationToMovement = Movement->bOrientRotationToMovement;
        bSavedUseControllerRotationYaw = OwnerCharacter->bUseControllerRotationYaw;
        bRotationSettingsSaved = true;
    }

    Movement->bOrientRotationToMovement = false;
    OwnerCharacter->bUseControllerRotationYaw = true;
    CurrentTarget = NewTarget;

    NewTarget->SetTargetLockMarkerVisible(true);

    LostSightTime = 0.f;
    AccumulatedMouseX = 0.f;

    SetComponentTickEnabled(true);
}

void UTargetLockComponent::UnlockTarget()
{
	if (CurrentTarget.IsValid())
    {
        CurrentTarget->SetTargetLockMarkerVisible(false);
    }

 	if (IsValid(OwnerCharacter) && bRotationSettingsSaved)
    {
        OwnerCharacter->GetCharacterMovement()->bOrientRotationToMovement = bSavedOrientRotationToMovement;
        OwnerCharacter->bUseControllerRotationYaw = bSavedUseControllerRotationYaw;
    }

    bRotationSettingsSaved = false;

    CurrentTarget.Reset();

    AccumulatedMouseX = 0.f;
    LostSightTime = 0.f;

    LastMouseInputTime = -1.0;
    LastSwitchTime = -100.0;

    bSwitchConsumed = false;

    SetComponentTickEnabled(false);
}

void UTargetLockComponent::UpdateCameraRotation(float DeltaTime)
{
    APlayerController* PC = GetPlayerController();
    AEnemyCharacter* Target = CurrentTarget.Get();

    if (!PC || !IsValid(Target))
    {
        return;
    }

    const FVector TargetLocation = GetCurrentTargetLocation();

    FVector CameraLocation;
    FRotator CameraRotation;

    PC->GetPlayerViewPoint(CameraLocation, CameraRotation);

    FRotator DesiredRotation = (TargetLocation - CameraLocation).Rotation();

    DesiredRotation.Pitch = -25.f;
    DesiredRotation.Roll = 0.f;

    const FRotator NewRotation = FMath::RInterpTo(PC->GetControlRotation(), DesiredRotation, DeltaTime, CameraInterpSpeed);
    PC->SetControlRotation(NewRotation);
}

void UTargetLockComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    AEnemyCharacter* Target = CurrentTarget.Get();

    if (!GetPlayerController() || !IsValidTarget(Target, UnlockRange))
    {
        UnlockTarget();
        return;
    }

    UAbilitySystemComponent* ASC = OwnerCharacter->GetAbilitySystemComponent();

    if (!ASC || ASC->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Dead) ||
        ASC->HasMatchingGameplayTag(WooSaGameplayTags::Player_Status_Fishing))
    {
        UnlockTarget();
        return;
    }

    if (!HasLineOfSight(Target))
    {
        LostSightTime += DeltaTime;

        if (LostSightTime >= LostSightDelay)
        {
            UnlockTarget();
            return;
        }
    }
    else
    {
        LostSightTime = 0.f;
    }

    const double CurrentTime = GetWorld()->GetTimeSeconds();

    if (CurrentTime - LastMouseInputTime > 0.15)
    {
        AccumulatedMouseX = 0.f;
        bSwitchConsumed = false;
    }

    UpdateCameraRotation(DeltaTime);
}

AEnemyCharacter* UTargetLockComponent::FindSwitchTarget(float Direction) const
{
    AEnemyCharacter* LockedEnemy = CurrentTarget.Get();

    if (!IsValid(LockedEnemy))
    {
        return nullptr;
    }

    FVector2D CurrentPosition;

    if (!GetTargetScreenPosition(LockedEnemy, CurrentPosition))
    {
        return nullptr;
    }

    TArray<AEnemyCharacter*> Enemies;
    GetNearbyEnemies(Enemies);

    AEnemyCharacter* BestTarget = nullptr;

    float BestScore = TNumericLimits<float>::Max();

    for (AEnemyCharacter* Enemy : Enemies)
    {
        if (Enemy == LockedEnemy)
        {
            continue;
        }

        FVector2D CandidatePosition;

        if (!GetTargetScreenPosition(Enemy, CandidatePosition))
        {
            continue;
        }

        const float DeltaX = CandidatePosition.X - CurrentPosition.X;
        const float DeltaY = CandidatePosition.Y - CurrentPosition.Y;

        if (Direction > 0.f && DeltaX <= 10.f)
        {
            continue;
        }

        if (Direction < 0.f && DeltaX >= -10.f)
        {
            continue;
        }

        if (!HasLineOfSight(Enemy))
        {
            continue;
        }

        const float Score = FMath::Abs(DeltaX) + FMath::Abs(DeltaY) * 1.5f;

        if (Score < BestScore)
        {
            BestScore = Score;
            BestTarget = Enemy;
        }
    }

    return BestTarget;
}

void UTargetLockComponent::HandleLookInput(float MouseX)
{
    if (!IsTargetLocked() || FMath::IsNearlyZero(MouseX))
    {
        return;
    }

    const double CurrentTime = GetWorld()->GetTimeSeconds();
    const bool bDirectionChanged = AccumulatedMouseX * MouseX < 0.f;

    if (bDirectionChanged)
    {
        AccumulatedMouseX = 0.f;
        bSwitchConsumed = false;
    }

    LastMouseInputTime = CurrentTime;

    if (bSwitchConsumed)
    {
        return;
    }

    AccumulatedMouseX += MouseX;

    if (FMath::Abs(AccumulatedMouseX) < SwitchThreshold)
    {
        return;
    }

    if (CurrentTime - LastSwitchTime < SwitchCooldown)
    {
        return;
    }

    const float Direction = FMath::Sign(AccumulatedMouseX);

    AEnemyCharacter* NewTarget = FindSwitchTarget(Direction);

    if (NewTarget)
    {
        SetTarget(NewTarget);
        LastSwitchTime = CurrentTime;
    }

    AccumulatedMouseX = Direction * SwitchThreshold;
    bSwitchConsumed = true;
}