#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TargetLockComponent.generated.h"

class AWooSaCharacter;
class AEnemyCharacter;
class APlayerController;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WOOSA_API UTargetLockComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UTargetLockComponent();

    UFUNCTION(BlueprintCallable, Category = "TargetLock")
    void ToggleTargetLock();

    UFUNCTION(BlueprintCallable, Category = "TargetLock")
    void UnlockTarget();

    void HandleLookInput(float MouseX);

    UFUNCTION(BlueprintPure, Category = "TargetLock")
    bool IsTargetLocked() const;

    UFUNCTION(BlueprintPure, Category = "TargetLock")
    AEnemyCharacter* GetCurrentTarget() const;

	UFUNCTION(BlueprintPure, Category = "TargetLock")
	FVector GetCurrentTargetLocation() const;

protected:
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

#pragma region TargetLockSettings

    UPROPERTY(EditDefaultsOnly, Category = "TargetLock")
    float LockRange = 2000.f;

    UPROPERTY(EditDefaultsOnly, Category = "TargetLock")
    float UnlockRange = 2500.f;

    UPROPERTY(EditDefaultsOnly, Category = "TargetLock")
    float CameraInterpSpeed = 12.f;

    UPROPERTY(EditDefaultsOnly, Category = "TargetLock")
    float TargetHeightOffset = 30.f;

    UPROPERTY(EditDefaultsOnly, Category = "TargetLock")
    float SwitchThreshold = 12.f;

    UPROPERTY(EditDefaultsOnly, Category = "TargetLock")
    float SwitchCooldown = 0.3f;

    UPROPERTY(EditDefaultsOnly, Category = "TargetLock")
    float LostSightDelay = 1.f;

#pragma endregion

private:
    UPROPERTY(Transient)
    TObjectPtr<AWooSaCharacter> OwnerCharacter;

    TWeakObjectPtr<AEnemyCharacter> CurrentTarget;

    float AccumulatedMouseX = 0.f;
    double LastMouseInputTime = -1.0;
    double LastSwitchTime = -100.0;
    float LostSightTime = 0.f;
    bool bSwitchConsumed = false;

    APlayerController* GetPlayerController() const;

    void GetNearbyEnemies(TArray<AEnemyCharacter*>& OutEnemies) const;

    AEnemyCharacter* FindBestTarget() const;
    AEnemyCharacter* FindSwitchTarget(float Direction) const;

    bool IsValidTarget(AEnemyCharacter* Enemy, float Range) const;
    bool HasLineOfSight(AEnemyCharacter* Enemy) const;
    bool GetTargetScreenPosition(AEnemyCharacter* Enemy, FVector2D& OutPosition) const;

    void SetTarget(AEnemyCharacter* NewTarget);
    void UpdateCameraRotation(float DeltaTime);

	bool bSavedOrientRotationToMovement = true;
    bool bSavedUseControllerRotationYaw = false;
    bool bRotationSettingsSaved = false;
};