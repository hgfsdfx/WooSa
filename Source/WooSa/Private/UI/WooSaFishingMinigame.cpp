#include "UI/WooSaFishingMinigame.h"
#include "Components/Image.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Engine/Texture2D.h"
#include "TextureResource.h"

void UWooSaFishingMinigame::NativeConstruct()
{
    Super::NativeConstruct();

    SwingTime = 0.f;
    bFishSpawned = false;

    if (HookImage)
    {
        HookImage->SetRenderTransformPivot(
            FVector2D(0.5f, 0.f));
    }
}

void UWooSaFishingMinigame::NativeTick(
    const FGeometry& MyGeometry,
    float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    if (!GameArea || !HookImage || !FishImage)
    {
        return;
    }

    const FVector2D AreaSize =
        GameArea->GetCachedGeometry().GetLocalSize();

    if (AreaSize.X <= 0.f || AreaSize.Y <= 0.f)
    {
        return;
    }

    UCanvasPanelSlot* HookSlot =
        Cast<UCanvasPanelSlot>(HookImage->Slot);

    UCanvasPanelSlot* FishSlot =
        Cast<UCanvasPanelSlot>(FishImage->Slot);

    if (!HookSlot || !FishSlot)
    {
        return;
    }

    if (!bFishSpawned)
    {
        const float MaxFishX =
            FMath::Max(0.f, AreaSize.X - FishSlot->GetSize().X);

        const float MaxFishY =
            FMath::Max(0.f, AreaSize.Y - FishSlot->GetSize().Y);

        const float RandomX = FMath::FRandRange(0.f, MaxFishX);
        const float RandomY = FMath::FRandRange(MaxFishY * 0.3f, MaxFishY);

        FishSlot->SetPosition(FVector2D(RandomX, RandomY));

        HookSlot->SetAnchors(FAnchors(0.f, 0.f));
        HookSlot->SetAlignment(FVector2D::ZeroVector);

        const float HookX =
            (AreaSize.X - HookSlot->GetSize().X) * 0.5f-570;

        HookSlot->SetPosition(FVector2D(HookX, 20.f));
        bFishSpawned = true;
    }

    if (bRoundFinished)
    {
        return;
    }

    if (bIsFiring)
    {
        UpdateShot(InDeltaTime);
        return;
    }

    SwingTime += InDeltaTime;

    const float SwingAngle =
        FMath::Sin(SwingTime * SwingSpeed) * MaxSwingAngle;

    HookImage->SetRenderTransformAngle(SwingAngle);
}

void UWooSaFishingMinigame::FireHook()
{
    if (!bFishSpawned || bIsFiring || bRoundFinished ||
        AttemptsRemaining <= 0)
    {
        return;
    }

    AttemptsRemaining--;

    const FGeometry& AreaGeometry = GameArea->GetCachedGeometry();
    const FGeometry& HookGeometry = HookImage->GetCachedGeometry();
    const FGeometry& FishGeometry = FishImage->GetCachedGeometry();

    const FVector2D AreaSize = AreaGeometry.GetLocalSize();
    const FVector2D HookSize = HookGeometry.GetLocalSize();

    const FVector2D HookTop = AreaGeometry.AbsoluteToLocal(
        HookGeometry.LocalToAbsolute(FVector2D(HookSize.X * 0.5f, 0.f)));

    const FVector2D HookTip = AreaGeometry.AbsoluteToLocal(
        HookGeometry.LocalToAbsolute(FVector2D(HookSize.X * 0.5f, HookSize.Y)));

    ShotDirection = (HookTip - HookTop).GetSafeNormal();

    if (ShotDirection.Y <= 0.f)
    {
        AttemptsRemaining++;
        return;
    }

    HookBaseTranslation = HookImage->GetRenderTransform().Translation;
    FishBaseTranslation = FishImage->GetRenderTransform().Translation;

    TargetDistance = (AreaSize.Y - HookTip.Y) / ShotDirection.Y;

    if (ShotDirection.X > 0.f)
    {
        TargetDistance = FMath::Min(
            TargetDistance, (AreaSize.X - HookTip.X) / ShotDirection.X);
    }
    else if (ShotDirection.X < 0.f)
    {
        TargetDistance = FMath::Min(
            TargetDistance, -HookTip.X / ShotDirection.X);
    }

    TargetDistance = FMath::Max(0.0, TargetDistance);

    bCaughtFish = false;

UTexture2D* FishTexture =
    Cast<UTexture2D>(FishImage->GetBrush().GetResourceObject());

if (FishTexture && FishTexture->GetPlatformData())
{
    FTexturePlatformData* Data = FishTexture->GetPlatformData();

    if (Data->Mips.Num() > 0 &&
        (Data->PixelFormat == PF_B8G8R8A8 ||
         Data->PixelFormat == PF_R8G8B8A8))
    {
        FTexture2DMipMap& Mip = Data->Mips[0];

        const uint8* Pixels =
            static_cast<const uint8*>(Mip.BulkData.LockReadOnly());

        const FVector2D FishSize = FishGeometry.GetLocalSize();

        if (Pixels && FishSize.X > 0.f && FishSize.Y > 0.f)
        {
            const int32 Steps = FMath::Max(
                1, FMath::CeilToInt(TargetDistance * 2.0));

            for (int32 Step = 0; Step <= Steps; Step++)
            {
                const double Distance =
                    TargetDistance * Step / Steps;

                const FVector2D Point =
                    HookTip + ShotDirection * Distance;

                const FVector2D FishLocal =
                    FishGeometry.AbsoluteToLocal(
                        AreaGeometry.LocalToAbsolute(Point));

                if (FishLocal.X < 0 || FishLocal.Y < 0 ||
                    FishLocal.X >= FishSize.X ||
                    FishLocal.Y >= FishSize.Y)
                {
                    continue;
                }

                const int32 X = FMath::FloorToInt(
                    FishLocal.X / FishSize.X * Mip.SizeX);

                const int32 Y = FMath::FloorToInt(
                    FishLocal.Y / FishSize.Y * Mip.SizeY);

                const int64 AlphaIndex =
                    (static_cast<int64>(Y) * Mip.SizeX + X) * 4 + 3;

                if (AlphaIndex >= Mip.BulkData.GetBulkDataSize())
                {
                    continue;
                }

                if (Pixels[AlphaIndex] >= 128)
                {
                    bCaughtFish = true;
                    TargetDistance = Distance;
                    break;
                }
            }
        }

        Mip.BulkData.Unlock();
    }
}

    TravelDistance = 0.0;
    bIsFiring = true;
    bIsReturning = false;
}

void UWooSaFishingMinigame::UpdateShot(float DeltaTime)
{
    if (!bIsReturning)
    {
        TravelDistance += FireSpeed * DeltaTime;

        if (TravelDistance >= TargetDistance)
        {
            TravelDistance = TargetDistance;
            bIsReturning = true;
        }
    }
    else
    {
        TravelDistance -= ReturnSpeed * DeltaTime;

        TravelDistance = FMath::Max(0.0, TravelDistance);

        if (bCaughtFish)
        {
            FishImage->SetRenderTranslation(
                FishBaseTranslation +
                ShotDirection * (TravelDistance - TargetDistance));
        }
    }

    HookImage->SetRenderTranslation(
        HookBaseTranslation + ShotDirection * TravelDistance);

    if (bIsReturning && TravelDistance <= 0.0)
    {
        bIsFiring = false;
        bIsReturning = false;

        if (bCaughtFish || AttemptsRemaining <= 0)
        {
            bRoundFinished = true;

            OnMinigameFinished.ExecuteIfBound(bCaughtFish);
        }
    }
}