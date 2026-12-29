// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/BaseCharacter.h"
#include "GameplayTagContainer.h"
#include "WooSaCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UDataAsset_InputConfig;
struct FInputActionValue;
class UWooSaCombatComponent;
class UTargetLockComponent;

/**
 * 
 */
UCLASS()
class WOOSA_API AWooSaCharacter : public ABaseCharacter
{
	GENERATED_BODY()

public:
	AWooSaCharacter();

protected:
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    bool bCharacterDataInitialized = false;

#pragma region Components
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat", meta = (AllowPrivateAccess = "true"))
	UWooSaCombatComponent* WooSaCombatComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Fishing")
	TSubclassOf<class UWooSaFishingAbility> FishingAbilityClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TargetLock", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UTargetLockComponent> TargetLockComponent;

#pragma endregion

#pragma region Inputs

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "CharacterData", meta = (AllowPrivateAccess = "true"))
	UDataAsset_InputConfig* InputConfigDataAsset;

	void Input_Move(const FInputActionValue& InputActionValue);
	void Input_Look(const FInputActionValue& InputActionValue);
	void Input_Jump(const FInputActionValue& InputActionValue);
	void Input_StopJumping(const FInputActionValue& InputActionValue);
	void Input_Sprint(const FInputActionValue& InputActionValue);
	void Input_StopSprint(const FInputActionValue& InputActionValue);
	void Input_Interact(const FInputActionValue& InputActionValue);
	void Input_TargetLock(const FInputActionValue& InputActionValue);

	void Input_AbilityInputPressed(FGameplayTag InInputTag);
	void Input_AbilityInputReleased(FGameplayTag InInputTag);

#pragma endregion

#pragma region Movement

    UPROPERTY(EditDefaultsOnly, Category = "WooSa|Movement")
    float BaseWalkSpeed = 400.f;

    UPROPERTY(EditDefaultsOnly, Category = "WooSa|Movement")
    float SprintMultiplier = 1.5f;

    float BonusMoveSpeed = 0.f;
    bool bIsSprinting = false;
    void RefreshMovementSpeed();

#pragma endregion

#pragma region Interaction

    // 상호작용 가능 거리
    UPROPERTY(EditDefaultsOnly, Category = "WooSa|Interaction",meta = (ClampMin = "0.0"))
    float InteractionDistance = 250.f;

    AActor* FindInteractionTarget() const;

#pragma endregion

#pragma region Death

    UPROPERTY(EditDefaultsOnly,Category = "WooSa|Death", meta = (ClampMin = "0.1"))
    float RespawnDelay = 2.f;

    bool bIsDead = false;

    FDelegateHandle DeathTagChangedHandle;
    FTimerHandle RespawnTimerHandle;

    void HandleDeathTagChanged(FGameplayTag Tag, int32 NewCount);
    void HandlePlayerDeath();
    void RespawnPlayer();

#pragma endregion

public:
	bool FindFishingWater(FHitResult& OutHit) const;
	UFUNCTION(BlueprintPure, Category = "Fishing")
	
    bool IsFishing() const;
	FORCEINLINE UWooSaCombatComponent* GetWooSaCombatComponent() const { return WooSaCombatComponent; }

	bool RestoreAtRestPoint();

	UFUNCTION(BlueprintPure, Category = "TargetLock")
	UTargetLockComponent* GetTargetLockComponent() const{ return TargetLockComponent; }
};
