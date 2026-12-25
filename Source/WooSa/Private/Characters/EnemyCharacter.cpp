// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/EnemyCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/Combat/EnemyCombatComponent.h"
#include "Engine/AssetManager.h"
#include "DataAssets/CharacterInit/DataAsset_CharacterInitData.h"
#include "Components/WidgetComponent.h"
#include "UI/EnemyStatusWidget.h"
#include "AbilitySystem/WooSaAbilitySystemComponent.h"
#include "AbilitySystem/WooSaAttributeSet.h"
#include "TimerManager.h"
#include "AIController.h"
#include "BrainComponent.h"
#include "WooSaGameplayTags.h"
#include "Items/Weapons/WeaponBase.h"
#include "GameInstance/WooSaGameInstance.h"
#include "GameFramework/Pawn.h"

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
	EnemyStatusWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("EnemyStatusWidgetComponent"));
	EnemyStatusWidgetComponent->SetupAttachment(GetRootComponent());
	EnemyStatusWidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, 120.f));
	EnemyStatusWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	EnemyStatusWidgetComponent->SetDrawSize(FVector2D(220.f, 40.f));
	EnemyStatusWidgetComponent->SetPivot(FVector2D(0.5f, 0.5f));
	EnemyStatusWidgetComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	EnemyStatusWidgetComponent->SetVisibility(false);

    TargetLockWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("TargetLockWidgetComponent"));
    TargetLockWidgetComponent->SetupAttachment(GetRootComponent());
    TargetLockWidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, 30.f));
    TargetLockWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
    TargetLockWidgetComponent->SetDrawSize(FVector2D(32.f, 32.f));
    TargetLockWidgetComponent->SetPivot(FVector2D(0.5f, 0.5f));
    TargetLockWidgetComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    TargetLockWidgetComponent->SetVisibility(false);
}

void AEnemyCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	InitEnemyData();
}

void AEnemyCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(StatusWidgetTimerHandle);

	if (WooSaAbilitySystemComponent)
    {
		if (DeathTagChangedHandle.IsValid())
		{
			WooSaAbilitySystemComponent->UnregisterGameplayTagEvent(DeathTagChangedHandle,WooSaGameplayTags::Shared_Status_Dead,EGameplayTagEventType::NewOrRemoved);
			DeathTagChangedHandle.Reset();
		}
        WooSaAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UWooSaAttributeSet::GetCurrentHealthAttribute()).RemoveAll(this);
        WooSaAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UWooSaAttributeSet::GetMaxHealthAttribute()).RemoveAll(this);
    }

    if (EnemyCombatComponent)
    {
        EnemyCombatComponent->OnDeceptionChanged.RemoveAll(this);
    }

	if (InitDataLoadHandle.IsValid())
	{
		InitDataLoadHandle->CancelHandle();
		InitDataLoadHandle.Reset();
		InitState = EInitState::NotStarted;
	}

	Super::EndPlay(EndPlayReason);
}

void AEnemyCharacter::BeginPlay()
{
    Super::BeginPlay();

	// 최초 배치 위치 저장
	InitialSpawnTransform = GetActorTransform();

	// 사망 태그 변경 감지
	if (HasAuthority() && WooSaAbilitySystemComponent)
	{
		DeathTagChangedHandle = WooSaAbilitySystemComponent->RegisterGameplayTagEvent(WooSaGameplayTags::Shared_Status_Dead,EGameplayTagEventType::NewOrRemoved).AddUObject(this,&AEnemyCharacter::HandleDeathTagChanged);
	}

    EnemyStatusWidgetComponent->InitWidget();
    EnemyStatusWidget = Cast<UEnemyStatusWidget>(EnemyStatusWidgetComponent->GetUserWidgetObject());
    if (!EnemyStatusWidget)
    {
        return;
    }

    // 현재 체력 변경 감지
    WooSaAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UWooSaAttributeSet::GetCurrentHealthAttribute()).AddUObject(this, &AEnemyCharacter::HandleHealthChanged);

    // 최대 체력 변경 감지
    WooSaAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UWooSaAttributeSet::GetMaxHealthAttribute()).AddUObject(this, &AEnemyCharacter::HandleMaxHealthChanged);

    // 기만 게이지 변경 감지
    EnemyCombatComponent->OnDeceptionChanged.AddUObject(this, &AEnemyCharacter::HandleDeceptionChanged);

    // 초기 수치 반영
    RefreshHealthBar();
    HandleDeceptionChanged(EnemyCombatComponent->GetCurrentDeception(), EnemyCombatComponent->GetMaxDeception());
    HideStatusWidget();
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

void AEnemyCharacter::HandleHealthChanged(const FOnAttributeChangeData& Data)
{
    RefreshHealthBar();

    if (Data.NewValue <= 0.f)
    {
        GetWorldTimerManager().ClearTimer(StatusWidgetTimerHandle);

        HideStatusWidget();
        return;
    }

    if (!IsEnemyDataReady())
    {
        return;
    }

    if (Data.NewValue < Data.OldValue)
    {
        ShowStatusWidget();
    }
}

void AEnemyCharacter::HandleMaxHealthChanged(const FOnAttributeChangeData& Data)
{
    RefreshHealthBar();
}

void AEnemyCharacter::HandleDeceptionChanged(float CurrentDeception,float MaxDeception)
{
    if (!EnemyStatusWidget)
    {
        return;
    }

    EnemyStatusWidget->UpdateDeception(CurrentDeception, MaxDeception);

	if (CurrentDeception > 0.f && IsEnemyDataReady() && WooSaAttributeSet->GetCurrentHealth() > 0.f)
    {
        ShowStatusWidget();
    }
}

void AEnemyCharacter::RefreshHealthBar()
{
    if (!EnemyStatusWidget || !WooSaAttributeSet)
    {
        return;
    }

    EnemyStatusWidget->UpdateHealth(WooSaAttributeSet->GetCurrentHealth(), WooSaAttributeSet->GetMaxHealth());
}

void AEnemyCharacter::ShowStatusWidget()
{
    if (!EnemyStatusWidget)
    {
        return;
    }

    EnemyStatusWidgetComponent->SetVisibility(true);

    GetWorldTimerManager().SetTimer(StatusWidgetTimerHandle, this, &AEnemyCharacter::HideStatusWidget, StatusWidgetDisplayTime, false);
}

void AEnemyCharacter::HideStatusWidget()
{
    EnemyStatusWidgetComponent->SetVisibility(false);
}

void AEnemyCharacter::HandleDeathTagChanged(FGameplayTag Tag, int32 NewCount)
{
    if (NewCount > 0)
    {
        DeactivateEnemy();
    }
}

void AEnemyCharacter::DeactivateEnemy()
{
    if (AAIController* AIController = Cast<AAIController>(GetController()))
    {
        AIController->StopMovement();

        if (UBrainComponent* Brain = AIController->GetBrainComponent())
        {
            Brain->StopLogic(TEXT("Enemy Dead"));
        }
    }

    WooSaAbilitySystemComponent->CancelAllAbilities();

    StopAnimMontage();

    EnemyCombatComponent->ToggleWeaponCollision(false);

    GetCharacterMovement()->StopMovementImmediately();
    GetCharacterMovement()->DisableMovement();
    GetWorldTimerManager().ClearTimer(StatusWidgetTimerHandle);

    HideStatusWidget();
    SetTargetLockMarkerVisible(false);

    if (AWeaponBase* Weapon = EnemyCombatComponent->GetCharacterCurrentEquippedWeapon())
    {
        Weapon->SetActorHiddenInGame(true);
    }

    SetActorEnableCollision(false);
    SetActorHiddenInGame(true);
}

void AEnemyCharacter::ResetEnemyAtRest()
{
    if (!HasAuthority() || !bResetOnRest || !IsEnemyDataReady() || !IsValid(WooSaAbilitySystemComponent) || !IsValid(WooSaAttributeSet))
    {
        return;
    }

    AAIController* AIController = Cast<AAIController>(GetController());

    if (AIController)
    {
        AIController->StopMovement();

        if (UBrainComponent* Brain = AIController->GetBrainComponent())
        {
            Brain->StopLogic(TEXT("Rest Reset"));
        }
    }

    WooSaAbilitySystemComponent->CancelAllAbilities();

    StopAnimMontage();
    EnemyCombatComponent->ToggleWeaponCollision(false);
    EnemyCombatComponent->ResetDeceptionAtRest();

    GetCharacterMovement()->StopMovementImmediately();
    SetActorLocationAndRotation(InitialSpawnTransform.GetLocation(), InitialSpawnTransform.GetRotation(), false, nullptr, ETeleportType::TeleportPhysics);

    WooSaAbilitySystemComponent->SetNumericAttributeBase(UWooSaAttributeSet::GetCurrentHealthAttribute(), WooSaAttributeSet->GetMaxHealth());
    if (WooSaAbilitySystemComponent->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Dead))
    {
        WooSaAbilitySystemComponent->RemoveLooseGameplayTag(WooSaGameplayTags::Shared_Status_Dead);
    }

    bRewardGranted = false;
    SetActorHiddenInGame(false);
    SetActorEnableCollision(true);
    GetCharacterMovement()->SetMovementMode(MOVE_Walking);

    if (AWeaponBase* Weapon = EnemyCombatComponent->GetCharacterCurrentEquippedWeapon())
    {
        Weapon->SetActorHiddenInGame(false);
    }

    GetWorldTimerManager().ClearTimer(StatusWidgetTimerHandle);
    RefreshHealthBar();
    HideStatusWidget();
    if (AIController)
    {
        if (UBrainComponent* Brain = AIController->GetBrainComponent())
        {
            Brain->RestartLogic();
        }
    }
}

void AEnemyCharacter::SetTargetLockMarkerVisible(bool bVisible)
{
    if (!IsValid(TargetLockWidgetComponent))
    {
        return;
    }

    TargetLockWidgetComponent->SetVisibility(bVisible);
}

void AEnemyCharacter::GrantDeathReward(AActor* Attacker)
{
    if (!HasAuthority() || bRewardGranted || !IsValid(Attacker))
    {
        return;
    }

    if (!WooSaAbilitySystemComponent || !WooSaAbilitySystemComponent->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Dead))
    {
        return;
    }

    APawn* Killer = Cast<APawn>(Attacker);

    if (!Killer || !Killer->IsPlayerControlled())
    {
        Killer = Attacker->GetInstigator();
    }

    if (!IsValid(Killer) || !Killer->IsPlayerControlled())
    {
        return;
    }

    UWooSaGameInstance* GI = GetGameInstance<UWooSaGameInstance>();

    if (!GI)
    {
        return;
    }

    bRewardGranted = true;

    GI->GrantKillReward(GoldReward, ExperienceReward);
}