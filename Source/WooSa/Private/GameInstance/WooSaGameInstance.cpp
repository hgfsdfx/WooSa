#include "GameInstance/WooSaGameInstance.h"

void UWooSaGameInstance::SetLastRestPoint(FName InMapName, const FTransform& InTransform)
{
    LastRestMapName = InMapName;
    LastRestTransform = InTransform;

    bHasLastRestPoint = true;
}

bool UWooSaGameInstance::GetLastRestPoint(FName CurrentMapName, FTransform& OutTransform) const
{
    if (!bHasLastRestPoint || LastRestMapName != CurrentMapName)
    {
        return false;
    }

    OutTransform = LastRestTransform;

    return true;
}