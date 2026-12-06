// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/EnemyCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/Combat/EnemyCombatComponent.h"
#include "Engine/AssetManager.h"
#include "DataAssets/CharacterInit/DataAsset_CharacterInitData.h"

AEnemyCharacter::AEnemyCharacter()
{
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;

	GetCharacterMovement()->bUseControllerDesiredRotation = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f,180.f,0.f);
	GetCharacterMovement()->MaxWalkSpeed = 300.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 1000.f;

	EnemyCombatComponent = CreateDefaultSubobject<UEnemyCombatComponent>("EnemyCombatComponent");
}

void AEnemyCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	InitEnemyData();
}

void AEnemyCharacter::InitEnemyData()
{
	if (InitState != EInitState::NotStarted)
	{
		return;
	}

	if (CharacterInitData.IsNull())
	{
		UE_LOG(LogTemp, Warning, TEXT("%s has no CharacterInitData assigned."), *GetName());
		return;
	}

	InitState = EInitState::Loading;
	InitDataLoadHandle = UAssetManager::GetStreamableManager().RequestAsyncLoad(
		CharacterInitData.ToSoftObjectPath(),
		FStreamableDelegate::CreateUObject(this, &AEnemyCharacter::OnEnemyInitDataLoaded)
	);
	if (!InitDataLoadHandle.IsValid())
	{
		InitState = EInitState::NotStarted;
		UE_LOG(LogTemp, Warning, TEXT("%s could not request %s."), *GetName(), *CharacterInitData.ToString());
	}
}

void AEnemyCharacter::OnEnemyInitDataLoaded()
{
	UDataAsset_CharacterInitData* LoadedData = CharacterInitData.Get();
	if (LoadedData)
	{
		LoadedData->GiveToAbilitySystemComponent(WooSaAbilitySystemComponent);
		InitState = EInitState::Ready;
	}
	else
	{
		InitState = EInitState::NotStarted;
		UE_LOG(LogTemp, Warning, TEXT("%s could not load %s."), *GetName(), *CharacterInitData.ToString());
	}
	InitDataLoadHandle.Reset();
}

bool AEnemyCharacter::IsEnemyDataReady() const
{
	return InitState == EInitState::Ready;
}

void AEnemyCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (InitDataLoadHandle.IsValid())
	{
		InitDataLoadHandle->CancelHandle();
		InitDataLoadHandle.Reset();
		InitState = EInitState::NotStarted;
	}
	Super::EndPlay(EndPlayReason);
}
