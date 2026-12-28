#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WooSaFishingMinigame.generated.h"

class UImage;
class UCanvasPanel;
DECLARE_DELEGATE_OneParam(FOnFishingMinigameFinished, bool);

UCLASS()
class WOOSA_API UWooSaFishingMinigame : public UUserWidget
{
    GENERATED_BODY()

public:
    void FireHook();
    FOnFishingMinigameFinished OnMinigameFinished;

protected:
    virtual void NativeConstruct() override;

    virtual void NativeTick(
        const FGeometry& MyGeometry,
        float InDeltaTime) override;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UImage> HookImage;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UImage> FishImage;

    UPROPERTY(meta = (BindWidget))
    TObjectPtr<UCanvasPanel> GameArea;

    bool bFishSpawned = false;

    double SwimTime = 0.0;
    double SwimWidth = 0.0;
    double SwimCenterX = 0.0;

    double SwimSpeed = 120.0;

    double GetFishX(double AtTime, bool& bOutMovingRight) const;

    float SwingTime = 0.f;
    float SwingSpeed = 1.5f;
    float MaxSwingAngle = 45.f;

    bool bIsFiring = false;
    bool bIsReturning = false;
    bool bCaughtFish = false;
    bool bRoundFinished = false;

    int32 AttemptsRemaining = 1;

    float FireSpeed = 600.f;
    float ReturnSpeed = 400.f;

    double TravelDistance = 0.0;
    double TargetDistance = 0.0;

    FVector2D ShotDirection;
    FVector2D HookBaseTranslation;
    FVector2D FishBaseTranslation;

    void UpdateShot(float DeltaTime);
};