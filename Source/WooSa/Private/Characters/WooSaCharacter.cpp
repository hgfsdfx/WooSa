// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/WooSaCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputSubsystems.h"
#include "DataAssets/Input/DataAsset_InputConfig.h"
#include "Components/Input/WooSaInputComponent.h"
#include "WooSaGameplayTags.h"
#include "AbilitySystem/WooSaAbilitySystemComponent.h"
#include "DataAssets/CharacterInit/DataAsset_CharacterInitData.h"
#include "Components/Combat/WooSaCombatComponent.h"
#include "Interfaces/InteractionInterface.h"
#include "Engine/Engine.h"
#include "AbilitySystem/Abilities/WooSaFishingAbility.h"
#include "AbilitySystem/WooSaAttributeSet.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Components/Targeting/TargetLockComponent.h"
#include "Characters/EnemyCharacter.h"
#include "GameInstance/WooSaGameInstance.h"

AWooSaCharacter::AWooSaCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(38.f,90.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 350.f;
	CameraBoom->SocketOffset = FVector(0.f,0.f,60.f);
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom,USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f,500.f,0.f);		// 방향 전환 속도 설정
	GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;						// 이동 속도
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;		// 이동 입력을 놓았을 때 감속 설정
	GetCharacterMovement()->JumpZVelocity = 600.f;						// 점프의 높이를 결정하는 출발 속도
	GetCharacterMovement()->AirControl = 0.2f;							// 공중에서 방향을 바꾸는 정도

	WooSaCombatComponent = CreateDefaultSubobject<UWooSaCombatComponent>(TEXT("WooSaCombatComponent"));
    TargetLockComponent = CreateDefaultSubobject<UTargetLockComponent>(TEXT("TargetLockComponent"));

	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

void AWooSaCharacter::BeginPlay()
{
    Super::BeginPlay();

    RefreshMovementSpeed();

    if (HasAuthority() && IsValid(WooSaAbilitySystemComponent))
    {
        DeathTagChangedHandle = WooSaAbilitySystemComponent->RegisterGameplayTagEvent
        (WooSaGameplayTags::Shared_Status_Dead, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AWooSaCharacter::HandleDeathTagChanged);
    }
}

void AWooSaCharacter::PossessedBy(AController* NewController)
{
    Super::PossessedBy(NewController);

    if (bCharacterDataInitialized || CharacterInitData.IsNull())
    {
        return;
    }

    if (UDataAsset_CharacterInitData* LoadedData = CharacterInitData.LoadSynchronous())
    {
        bCharacterDataInitialized = true;

        LoadedData->GiveToAbilitySystemComponent(WooSaAbilitySystemComponent);

        if (IsPlayerControlled())
        {
            if (UWooSaGameInstance* GI = GetGameInstance<UWooSaGameInstance>())
            {
                GI->ApplyAllStatUpgrades(this);
            }
        }
    }
}

void AWooSaCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	check(InputConfigDataAsset);

	ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer();

	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);

	check(Subsystem);

	Subsystem->AddMappingContext(InputConfigDataAsset->DefaultMappingContext,0);

	UWooSaInputComponent* WooSaInputComponent = CastChecked<UWooSaInputComponent>(PlayerInputComponent);

	WooSaInputComponent->BindNativeInputAction(InputConfigDataAsset,WooSaGameplayTags::InputTag_Move,ETriggerEvent::Triggered,this,&ThisClass::Input_Move);
	WooSaInputComponent->BindNativeInputAction(InputConfigDataAsset,WooSaGameplayTags::InputTag_Look,ETriggerEvent::Triggered,this,&ThisClass::Input_Look);
	WooSaInputComponent->BindNativeInputAction(InputConfigDataAsset,WooSaGameplayTags::InputTag_Jump,ETriggerEvent::Started,this,&ThisClass::Input_Jump);
	WooSaInputComponent->BindNativeInputAction(InputConfigDataAsset,WooSaGameplayTags::InputTag_Jump,ETriggerEvent::Completed,this,&ThisClass::Input_StopJumping);
	WooSaInputComponent->BindNativeInputAction(InputConfigDataAsset,WooSaGameplayTags::InputTag_Jump,ETriggerEvent::Canceled,this,&ThisClass::Input_StopJumping);
	WooSaInputComponent->BindNativeInputAction(InputConfigDataAsset,WooSaGameplayTags::InputTag_Sprint,ETriggerEvent::Started,this,&ThisClass::Input_Sprint);
	WooSaInputComponent->BindNativeInputAction(InputConfigDataAsset,WooSaGameplayTags::InputTag_Sprint,ETriggerEvent::Completed,this,&ThisClass::Input_StopSprint);
	WooSaInputComponent->BindNativeInputAction(InputConfigDataAsset,WooSaGameplayTags::InputTag_Sprint,ETriggerEvent::Canceled,this,&ThisClass::Input_StopSprint);
	WooSaInputComponent->BindAbilityInputAction(InputConfigDataAsset,this,&ThisClass::Input_AbilityInputPressed,&ThisClass::Input_AbilityInputReleased);
	WooSaInputComponent->BindNativeInputAction(InputConfigDataAsset,WooSaGameplayTags::InputTag_Interact,ETriggerEvent::Started,this,&ThisClass::Input_Interact);
    WooSaInputComponent->BindNativeInputAction(InputConfigDataAsset, WooSaGameplayTags::InputTag_TargetLock,ETriggerEvent::Started,this,&ThisClass::Input_TargetLock
);
}

void AWooSaCharacter::Input_Move(const FInputActionValue& InputActionValue)
{	
    if (IsFishing())
    {
        return;
    }

    if (!Controller)
    {
        return;
    }

    const FVector2D MovementVector = InputActionValue.Get<FVector2D>();

    FRotator MovementRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);

    if (TargetLockComponent && TargetLockComponent->IsTargetLocked())
    {
        AEnemyCharacter* Target = TargetLockComponent->GetCurrentTarget();

        if (IsValid(Target))
        {
            const FVector ToTarget = (Target->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();

            if (!ToTarget.IsNearlyZero())
            {
                MovementRotation = FRotator(0.f, ToTarget.Rotation().Yaw, 0.f);
            }
        }
    }

    if (MovementVector.Y != 0.f)
    {
        const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);
        AddMovementInput(ForwardDirection, MovementVector.Y);
    }

    if (MovementVector.X != 0.f)
    {
        const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);
        AddMovementInput(RightDirection, MovementVector.X);
    }
}

void AWooSaCharacter::Input_Look(const FInputActionValue& InputActionValue)
{
    const FVector2D LookAxisVector = InputActionValue.Get<FVector2D>();

    if (TargetLockComponent && TargetLockComponent->IsTargetLocked())
    {
        TargetLockComponent->HandleLookInput(LookAxisVector.X);
        return;
    }

    if (LookAxisVector.X != 0.f)
    {
        AddControllerYawInput(LookAxisVector.X);
    }

    if (LookAxisVector.Y != 0.f)
    {
        AddControllerPitchInput(LookAxisVector.Y);
    }
}

void AWooSaCharacter::Input_Jump(const FInputActionValue& InputActionValue)
{
    if (IsFishing())
    {
        return;
    }

    if (Controller && Controller->IsMoveInputIgnored())
    {
        return;
    }

	Jump();
}

void AWooSaCharacter::Input_StopJumping(const FInputActionValue& InputActionValue)
{
	StopJumping();
}

void AWooSaCharacter::Input_Sprint(const FInputActionValue& InputActionValue)
{
    if (IsFishing())
    {
        return;
    }

	if (Controller && Controller->IsMoveInputIgnored())
    {
        return;
    }

    bIsSprinting = true;
    RefreshMovementSpeed();
}

void AWooSaCharacter::Input_StopSprint(const FInputActionValue& InputActionValue)
{
    bIsSprinting = false;
    RefreshMovementSpeed();
}

void AWooSaCharacter::Input_Interact(const FInputActionValue& InputActionValue)
{
    if (!IsPlayerControlled() || !IsValid(WooSaAbilitySystemComponent) ||
        WooSaAbilitySystemComponent->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Dead))
    {
        return;
    }

    const bool bFishing = WooSaAbilitySystemComponent->HasMatchingGameplayTag(WooSaGameplayTags::Player_Status_Fishing);

    if (!bFishing)
    {
        if (AActor* Target = FindInteractionTarget())
        {
            IInteractionInterface::Execute_Interact(Target, this);
            return;
        }

        FHitResult WaterHit;
        if (!FindFishingWater(WaterHit))
        {
            return;
        }
    }

    if (FishingAbilityClass)
    {
        WooSaAbilitySystemComponent->TryActivateAbilityByClass(FishingAbilityClass);
    }
}

void AWooSaCharacter::Input_TargetLock(const FInputActionValue& InputActionValue)
{
    if (TargetLockComponent)
    {
        TargetLockComponent->ToggleTargetLock();
    }
}

AActor* AWooSaCharacter::FindInteractionTarget() const
{
    APlayerController* PlayerController = GetController<APlayerController>();

    if (!IsValid(PlayerController))
    {
        return nullptr;
    }

    FVector CameraLocation;
    FRotator CameraRotation;

    PlayerController->GetPlayerViewPoint( CameraLocation, CameraRotation);

    const float CameraDistance = FVector::Distance(CameraLocation, GetActorLocation());

    const FVector TraceStart = CameraLocation;
    const FVector TraceEnd = TraceStart + CameraRotation.Vector() * (CameraDistance + InteractionDistance);

    FHitResult HitResult;
    FCollisionQueryParams QueryParams;

    QueryParams.AddIgnoredActor(this);

    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);

    QueryParams.AddIgnoredActors(AttachedActors);

    const bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECC_Visibility, QueryParams);
    if (!bHit)
    {
        return nullptr;
    }

    AActor* HitActor = HitResult.GetActor();
    if (!IsValid(HitActor))
    {
        return nullptr;
    }

    if (!HitActor->Implements<UInteractionInterface>())
    {
        return nullptr;
    }

    if (FVector::DistSquared(GetActorLocation(), HitResult.ImpactPoint) > FMath::Square(InteractionDistance))
    {
        return nullptr;
    }

    FHitResult ObstacleHit;
    QueryParams.AddIgnoredActor(HitActor);
    if (GetWorld()->LineTraceSingleByChannel(ObstacleHit, GetActorLocation(), HitResult.ImpactPoint, ECC_Visibility, QueryParams))
    {
        return nullptr;
    }

    return HitActor;
}

void AWooSaCharacter::Input_AbilityInputPressed(FGameplayTag InInputTag)
{
    if (IsFishing())
    {
        return;
    }

	WooSaAbilitySystemComponent->OnAbilityInputPressed(InInputTag);
}

void AWooSaCharacter::Input_AbilityInputReleased(FGameplayTag InInputTag)
{
	WooSaAbilitySystemComponent->OnAbilityInputReleased(InInputTag);
}

void AWooSaCharacter::RefreshMovementSpeed()
{
    const float MoveSpeed = BaseWalkSpeed + BonusMoveSpeed;

    GetCharacterMovement()->MaxWalkSpeed = bIsSprinting ? MoveSpeed * SprintMultiplier : MoveSpeed;
}

bool AWooSaCharacter::RestoreAtRestPoint()
{
    if (!HasAuthority() || !IsValid(WooSaAbilitySystemComponent) || !IsValid(WooSaAttributeSet))
    {
        return false;
    }

    if (WooSaAbilitySystemComponent->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Dead))
    {
        return false;
    }

    WooSaAbilitySystemComponent->SetNumericAttributeBase(UWooSaAttributeSet::GetCurrentHealthAttribute(), WooSaAttributeSet->GetMaxHealth());
    WooSaAbilitySystemComponent->SetNumericAttributeBase(UWooSaAttributeSet::GetCurrentTalismansAttribute(), WooSaAttributeSet->GetMaxTalismans());
    WooSaAbilitySystemComponent->SetNumericAttributeBase(UWooSaAttributeSet::GetCurrentPotionAttribute(), WooSaAttributeSet->GetMaxPotion());

    FGameplayTagContainer CooldownTags;
    CooldownTags.AddTag(FGameplayTag::RequestGameplayTag(FName(TEXT("Player.Cooldown.Skill"))));
    WooSaAbilitySystemComponent->RemoveActiveEffectsWithGrantedTags(CooldownTags);

    return true;
}

void AWooSaCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    FHitResult Hit;

    if (!GEngine || !IsPlayerControlled() || !IsLocallyControlled())
    {
        return;
    }

    if (FishingAbilityClass && !IsFishing() && FindFishingWater(Hit) && !FindInteractionTarget())
    {
        GEngine->AddOnScreenDebugMessage(1001, 0.1f, FColor::Cyan, TEXT("F 낚시"));
    }
    else
    {
        GEngine->RemoveOnScreenDebugMessage(1001);
    }
}

void AWooSaCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    GetWorldTimerManager().ClearTimer(RespawnTimerHandle);

    if (IsValid(WooSaAbilitySystemComponent) && DeathTagChangedHandle.IsValid())
    {
        WooSaAbilitySystemComponent->UnregisterGameplayTagEvent(
                DeathTagChangedHandle,
                WooSaGameplayTags::Shared_Status_Dead,
                EGameplayTagEventType::NewOrRemoved
            );

        DeathTagChangedHandle.Reset();
    }

    Super::EndPlay(EndPlayReason);
}

void AWooSaCharacter::HandleDeathTagChanged(FGameplayTag Tag, int32 NewCount)
{
    if (NewCount <= 0 || bIsDead)
    {
        return;
    }

    if (!IsPlayerControlled())
    {
        return;
    }

    HandlePlayerDeath();
}

void AWooSaCharacter::HandlePlayerDeath()
{
    if (!HasAuthority() || bIsDead)
    {
        return;
    }

    bIsDead = true;

    if (UWooSaGameInstance* GI = GetGameInstance<UWooSaGameInstance>())
    {
        GI->ApplyDeathPenalty();
    }

    WooSaAbilitySystemComponent->CancelAllAbilities();
    
    StopAnimMontage();

    WooSaCombatComponent->ToggleWeaponCollision(false);

    GetCharacterMovement()->StopMovementImmediately();
    GetCharacterMovement()->DisableMovement();

    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        DisableInput(PC);
    }

    GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &AWooSaCharacter::RespawnPlayer, RespawnDelay, false);
}

void AWooSaCharacter::RespawnPlayer()
{
    if (!HasAuthority() || !bIsDead)
    {
        return;
    }

    const FString CurrentLevelName = UGameplayStatics::GetCurrentLevelName( this, true);

    UGameplayStatics::OpenLevel(this, FName(*CurrentLevelName));
}

bool AWooSaCharacter::FindFishingWater(FHitResult& OutHit) const
{
    if (bPressedJump || !GetCharacterMovement()->IsMovingOnGround())
    {
        return false;
    }

    const FVector Start = GetActorLocation();
    const FVector End = Start + GetActorForwardVector() * 300.f - FVector(0.f, 0.f, 150.f);

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);
    TArray<AActor*> AttachedActors;
    GetAttachedActors(AttachedActors);
    Params.AddIgnoredActors(AttachedActors);

    if (!GetWorld()->LineTraceSingleByChannel(OutHit, Start, End, ECC_Visibility, Params))
    {
        return false;
    }

    const AActor* Target = OutHit.GetActor();
    return Target && Target->ActorHasTag(TEXT("FishingWater"));
}

bool AWooSaCharacter::IsFishing() const
{
    return IsValid(WooSaAbilitySystemComponent) &&
        WooSaAbilitySystemComponent->HasMatchingGameplayTag(
            WooSaGameplayTags::Player_Status_Fishing);
}