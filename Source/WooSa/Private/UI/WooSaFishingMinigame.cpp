#include "UI/WooSaFishingMinigame.h"
#include "Components/Image.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Engine/Texture2D.h"
#include "TextureResource.h"
#include "Styling/SlateBrush.h"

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

void UWooSaFishingMinigame::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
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
        const double FishWidth = FishSlot->GetSize().X;

        const double VisibleFishWidth = FishWidth * (916.0 / 1774.0);

        SwimTime = 0.0;

        SwimCenterX = (AreaSize.X - FishWidth) * 0.5;

        SwimWidth = FMath::Max(0.0, AreaSize.X - VisibleFishWidth);

        const float MaxFishY = FMath::Max(0.f, AreaSize.Y - FishSlot->GetSize().Y);

        const float RandomY = FMath::FRandRange(MaxFishY * 0.3f, MaxFishY);

        FishSlot->SetPosition(FVector2D(SwimCenterX, RandomY));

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

    if (!bIsFiring)
    {
        SwimTime += InDeltaTime;

        bool bMovingRight = false;

        FVector2D FishPos = FishSlot->GetPosition();

        FishPos.X = GetFishX(SwimTime, bMovingRight);

        FishSlot->SetPosition(FishPos);

        const auto MirrorMode = bMovingRight ? ESlateBrushMirrorType::Horizontal : ESlateBrushMirrorType::NoMirror;

        if (FishImage->GetBrush().GetMirroring() != MirrorMode)
        {
            FSlateBrush FishBrush = FishImage->GetBrush();

            FishBrush.Mirroring = MirrorMode;

            FishImage->SetBrush(FishBrush);
        }
    }


    if (bIsFiring)
    {
        UpdateShot(InDeltaTime);
        return;
    }

    SwingTime += InDeltaTime;

    const float SwingAngle = FMath::Sin(SwingTime * SwingSpeed) * MaxSwingAngle;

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
            static const FVector2D HookEdgeUV[] =
            {
                {0.305, 0.580},
                {0.245, 0.683},
                {0.230, 0.770},
                {0.235, 0.829},
                {0.265, 0.892},
                {0.305, 0.936},
                {0.365, 0.971},
                {0.435, 0.983},
                {0.495, 0.972},
                {0.555, 0.943},
                {0.605, 0.899},
                {0.645, 0.839},
                {0.675, 0.742}
            };

            TArray<FVector2D> HookPoints;

            for (int32 i = 1; i < UE_ARRAY_COUNT(HookEdgeUV); ++i)
            {
                const FVector2D A = HookEdgeUV[i - 1] * HookSize;
                const FVector2D B = HookEdgeUV[i] * HookSize;

                const int32 Count = FMath::Max(
                    1, FMath::CeilToInt((B - A).Size()));

                for (int32 j = (i == 1 ? 0 : 1); j <= Count; ++j)
                {
                    const FVector2D LocalPoint = FMath::Lerp(
                        A, B, static_cast<double>(j) / Count);

                    HookPoints.Add(
                        FishGeometry.AbsoluteToLocal(
                            HookGeometry.LocalToAbsolute(LocalPoint)));
                }
            }

            const FVector2D FishStart = FishGeometry.AbsoluteToLocal(
                AreaGeometry.LocalToAbsolute(HookTip));

            const FVector2D FishEnd = FishGeometry.AbsoluteToLocal(
                AreaGeometry.LocalToAbsolute(
                    HookTip + ShotDirection * TargetDistance));

            const FVector2D FishDelta = FishEnd - FishStart;

            const bool bFishMirrored = FishImage->GetBrush().GetMirroring() == ESlateBrushMirrorType::Horizontal;

            const int32 Steps = FMath::Max(
                1, FMath::CeilToInt(TargetDistance * 2.0));

            const int64 PixelDataSize = Mip.BulkData.GetBulkDataSize();

            for (int32 Step = 0; Step <= Steps && !bCaughtFish; ++Step)
            {
                const double Ratio = static_cast<double>(Step) / Steps;
                const FVector2D Offset = FishDelta * Ratio;

                for (const FVector2D& HookPoint : HookPoints)
                {
                    const FVector2D FishLocal = HookPoint + Offset;

                    if (FishLocal.X < 0 || FishLocal.Y < 0 ||
                        FishLocal.X >= FishSize.X ||
                        FishLocal.Y >= FishSize.Y)
                    {
                        continue;
                    }

                    int32 X = FMath::FloorToInt(FishLocal.X / FishSize.X * Mip.SizeX);
                    if (bFishMirrored)
                    {
                        X = Mip.SizeX - 1 - X;
                    }

                    const int32 Y = FMath::FloorToInt(
                        FishLocal.Y / FishSize.Y * Mip.SizeY);

                    const int64 AlphaIndex =
                        (static_cast<int64>(Y) * Mip.SizeX + X) * 4 + 3;

                    if (AlphaIndex >= PixelDataSize)
                    {
                        continue;
                    }

                    if (Pixels[AlphaIndex] >= 128)
                    {
                        bCaughtFish = true;
                        TargetDistance *= Ratio;
                        break;
                    }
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

double UWooSaFishingMinigame::GetFishX(double AtTime, bool& bOutMovingRight) const
{
    if (SwimWidth <= UE_DOUBLE_SMALL_NUMBER)
    {
        bOutMovingRight = true;
        return SwimCenterX;
    }

    const double CycleDistance = SwimWidth * 2.0;

    const double Distance = FMath::Fmod(SwimWidth * 0.5 + AtTime * SwimSpeed, CycleDistance);

    bOutMovingRight = Distance < SwimWidth;

    const double Position = bOutMovingRight ? Distance : CycleDistance - Distance;

    return SwimCenterX - SwimWidth * 0.5 + Position;
}