// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/WooSaCharacterGameplayAbility.h"
#include "WooSaRightClikeAbility.generated.h"

/**
 * 
 */
UCLASS()
class WOOSA_API UWooSaRightClikeAbility : public UWooSaCharacterGameplayAbility
{
	GENERATED_BODY()
	
public:
	// 첫 번째 우클릭. 정면에 설치하면 허수아비를, 실패하면 nullptr를 반환한다.
    UFUNCTION(BlueprintCallable, Category = "Scarecrow")
    ABaseCharacter* TrySpawnScarecrowInFront();

    // 두 번째 우클릭. 이동에 성공했을 때만 허수아비를 제거한다.
    UFUNCTION(BlueprintCallable, Category = "Scarecrow")
    bool TryRecallToScarecrow(ABaseCharacter* Scarecrow);

    // GA 클래스 디폴트에서 BP_WooSa_RightClike를 지정한다.
    UPROPERTY(EditDefaultsOnly, Category = "Scarecrow")
    TSubclassOf<ABaseCharacter> ScarecrowClass;

    // 캐릭터 중심에서 정면 설치 지점까지의 수평 거리(cm).
    UPROPERTY(EditDefaultsOnly, Category = "Scarecrow", meta = (ClampMin = "0.0"))
    float SpawnDistance = 150.f;
};
