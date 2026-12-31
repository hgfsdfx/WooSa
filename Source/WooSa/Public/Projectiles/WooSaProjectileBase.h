// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WooSaProjectileBase.generated.h"

class UBoxComponent;
class UProjectileMovementComponent;
class UNiagaraComponent;
class UNiagaraSystem;
class UGameplayEffect;

UCLASS()
class WOOSA_API AWooSaProjectileBase : public AActor
{
	GENERATED_BODY()
	
public:
    AWooSaProjectileBase();

protected:
    virtual void OnConstruction(const FTransform& Transform) override;
    virtual void BeginPlay() override;
    virtual void LifeSpanExpired() override;

	UFUNCTION(BlueprintImplementableEvent, Category = "Projectile")
	void OnProjectileImpact(AActor* HitActor, const FHitResult& Hit);

#pragma region Components

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	TObjectPtr<UBoxComponent> CollisionBox;
	
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
    TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
    TObjectPtr<UNiagaraComponent> FlightEffect;

#pragma endregion

#pragma region Effects

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projectile|Effects")
    TObjectPtr<UNiagaraSystem> ImpactEffect;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projectile|Effects")
    TObjectPtr<UNiagaraSystem> ExpireEffect;

#pragma endregion

#pragma region Damage

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projectile|Damage")
    TSubclassOf<UGameplayEffect> DamageEffect;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Projectile|Damage", meta = (ClampMin = "0.0", ExposeOnSpawn = "true"))
    float DamageMultiplier = 1.f;

#pragma endregion

#pragma region Pierce

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Projectile|Pierce", meta = (ClampMin = "0", ExposeOnSpawn = "true"))
    int32 MaxHitCount = 1;

#pragma endregion

#pragma region Collision

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Projectile|Collision", meta = (ClampMin = "0.1", ExposeOnSpawn = "true"))
    float CollisionWidthMultiplier = 1.f;

#pragma endregion

private:
    bool bFinished = false;
    TSet<TWeakObjectPtr<AActor>> HitActors;

    UFUNCTION()
    void HandleOverlap(UPrimitiveComponent* Component, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 BodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void HandleStop(const FHitResult& Hit);

    void ResolveTarget(AActor* OtherActor, const FHitResult& Hit);
    void FinishImpact(AActor* HitActor, const FHitResult& Hit);
};
