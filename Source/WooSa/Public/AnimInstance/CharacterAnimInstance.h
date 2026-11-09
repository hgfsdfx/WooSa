// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstance/BaseAnimInstance.h"
#include "CharacterAnimInstance.generated.h"

class ABaseCharacter;
class UCharacterMovementComponent;

/**
 * 
 */
UCLASS()
class WOOSA_API UCharacterAnimInstance : public UBaseAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

protected:
	UPROPERTY()
	ABaseCharacter* OwningCharacter;							// 이 애니메이션 인스턴스를 사용하는 캐릭터

	UPROPERTY()
	UCharacterMovementComponent* OwningMovementComponent;		// 캐릭터의 현재 가속도를 읽기 위해 저장해 둔 이동 컴포넌트

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float GroundSpeed;											// XY 평면에서의 실제 이동 속력(cm/s)

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	bool bHasAcceleration;										// 이동 컴포넌트에 수평 가속도가 있는지 여부

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	bool bIsInAir = false;										// 캐릭터가 점프하거나 낙하하는 중인지 나타낸다.
};
