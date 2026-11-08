// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/WooSaCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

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
	GetCharacterMovement()->MaxWalkSpeed = 400.f;						// 이동 속도
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;		// 이동 입력을 놓았을 때 감속 설정
	GetCharacterMovement()->JumpZVelocity = 600.f;						// 점프의 높이를 결정하는 출발 속도
	GetCharacterMovement()->AirControl = 0.2f;							// 공중에서 방향을 바꾸는 정도
}