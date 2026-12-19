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

AWooSaCharacter::AWooSaCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(38.f,90.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 300.f;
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
}

void AWooSaCharacter::BeginPlay()
{
    Super::BeginPlay();

    RefreshMovementSpeed();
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
}

void AWooSaCharacter::Input_Move(const FInputActionValue& InputActionValue)
{	
	const FVector2D MovementVector = InputActionValue.Get<FVector2D>();

	const FRotator MovementRotation(0.f,Controller->GetControlRotation().Yaw,0.f);

	if (MovementVector.Y != 0.f)
	{
		const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);

		AddMovementInput(ForwardDirection,MovementVector.Y);
	}

	if (MovementVector.X != 0.f)
	{
		const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);

		AddMovementInput(RightDirection,MovementVector.X);
	}
}

void AWooSaCharacter::Input_Look(const FInputActionValue& InputActionValue)
{
	const FVector2D LookAxisVector = InputActionValue.Get<FVector2D>();
	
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

void AWooSaCharacter::Input_AbilityInputPressed(FGameplayTag InInputTag)
{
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