// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/BaseCharacter.h"
#include "EnemyCharacter.generated.h"

class UEnemyCombatComponent;
struct FStreamableHandle;

/**
 * 
 */
UCLASS()
class WOOSA_API AEnemyCharacter : public ABaseCharacter
{
	GENERATED_BODY()
	
public:
	AEnemyCharacter();

	UFUNCTION(BlueprintPure, Category = "WooSa|AI")
	bool IsEnemyDataReady() const;

protected:
	virtual void PossessedBy(AController* NewController) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	UEnemyCombatComponent* EnemyCombatComponent;

private:
	enum class EInitState : uint8 { NotStarted, Loading, Ready };
	EInitState InitState = EInitState::NotStarted;
	TSharedPtr<FStreamableHandle> InitDataLoadHandle;

	void InitEnemyData();
	void OnEnemyInitDataLoaded();

public:
	UFUNCTION(BlueprintPure, Category = "WooSa|Combat")
	FORCEINLINE UEnemyCombatComponent* GetEnemyCombatComponent() const { return EnemyCombatComponent;}
};
