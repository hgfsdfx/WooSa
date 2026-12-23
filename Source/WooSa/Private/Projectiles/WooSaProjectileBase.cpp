#include "Projectiles/WooSaProjectileBase.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "Characters/BaseCharacter.h"
#include "Characters/EnemyCharacter.h"
#include "Components/Combat/EnemyCombatComponent.h"
#include "WooSaGameplayTags.h"

AWooSaProjectileBase::AWooSaProjectileBase()
{
    PrimaryActorTick.bCanEverTick = false;

    InitialLifeSpan = 3.f;

    SpawnCollisionHandlingMethod = ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	SetRootComponent(CollisionSphere);
	CollisionSphere->InitSphereRadius(20.f);
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionSphere->SetCollisionObjectType(ECC_GameTraceChannel1);
	CollisionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionSphere->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	CollisionSphere->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	CollisionSphere->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Block);
	CollisionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	CollisionSphere->SetGenerateOverlapEvents(true);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->SetUpdatedComponent(CollisionSphere);
	ProjectileMovement->InitialSpeed = 1800.f;
	ProjectileMovement->MaxSpeed = 1800.f;
	ProjectileMovement->Velocity = FVector::ForwardVector;
	ProjectileMovement->bInitialVelocityInLocalSpace = true;
	ProjectileMovement->ProjectileGravityScale = 0.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bSweepCollision = true;

	FlightEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("FlightEffect"));
	FlightEffect->SetupAttachment(CollisionSphere);
}

void AWooSaProjectileBase::BeginPlay()
{
    Super::BeginPlay();

    ABaseCharacter* Source = Cast<ABaseCharacter>(GetInstigator());

    if (!IsValid(Source) || !DamageEffect)
    {
        Destroy();
        return;
    }

    CollisionSphere->IgnoreActorWhenMoving(Source, true);

    TArray<AActor*> AttachedActors;

    Source->GetAttachedActors(AttachedActors);

    for (AActor* Attached : AttachedActors)
    {
        CollisionSphere->IgnoreActorWhenMoving(Attached, true);
    }

    CollisionSphere->OnComponentBeginOverlap.AddUniqueDynamic(this, &ThisClass::HandleOverlap);
    ProjectileMovement->OnProjectileStop.AddUniqueDynamic(this, &ThisClass::HandleStop);

    TArray<AActor*> Targets;

    CollisionSphere->GetOverlappingActors(Targets, ABaseCharacter::StaticClass());

    for (AActor* Target : Targets)
    {
        ResolveTarget(Target, FHitResult(Target, nullptr, GetActorLocation(), -GetActorForwardVector()));

        if (bFinished)
        {
            break;
        }
    }
}

void AWooSaProjectileBase::LifeSpanExpired()
{
    if (!bFinished && ExpireEffect)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ExpireEffect, GetActorLocation(), GetActorRotation());
    }

    Super::LifeSpanExpired();
}

void AWooSaProjectileBase::HandleOverlap(UPrimitiveComponent* Component, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 BodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (bFromSweep)
    {
        ResolveTarget(OtherActor, SweepResult);
    }
    else
    {
        ResolveTarget(OtherActor, FHitResult(OtherActor, OtherComponent, GetActorLocation(), -GetActorForwardVector()));
    }
}

void AWooSaProjectileBase::HandleStop(const FHitResult& Hit)
{
    if (bFinished)
    {
        return;
    }

    bFinished = true;

    FinishImpact(Hit.GetActor(), Hit);
}

void AWooSaProjectileBase::ResolveTarget(AActor* OtherActor, const FHitResult& Hit)
{
    ABaseCharacter* Source = Cast<ABaseCharacter>(GetInstigator());
    ABaseCharacter* Target = Cast<ABaseCharacter>(OtherActor);

    if (bFinished || !HasAuthority() || !IsValid(Source) || !IsValid(Target) || Source == Target)
    {
        return;
    }

    UAbilitySystemComponent* SourceASC =  Source->GetAbilitySystemComponent();
    UAbilitySystemComponent* TargetASC = Target->GetAbilitySystemComponent();

    if (!IsValid(SourceASC) || !IsValid(TargetASC))
    {
        return;
    }

    if (TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Dead))
    {
        return;
    }

    AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(Source);

    const bool bPlayerSide = Target->IsPlayerControlled() || TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Player_Summon);

    if (Enemy)
    {
        if (!bPlayerSide)
        {
            return;
        }
    }
    else
    {
        if (!Target->IsA<AEnemyCharacter>())
        {
            return;
        }
    }

    bFinished = true;

    if (TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Invincible))
    {
        if (Enemy && Target->IsPlayerControlled() && TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Player_Status_PerfectDodge))
        {
            Enemy->GetEnemyCombatComponent()->RegisterPerfectDodge();
        }

        Destroy();
        return;
    }

    FGameplayEffectContextHandle Context = SourceASC->MakeEffectContext();
    Context.AddInstigator(Source, this);
    Context.AddHitResult(Hit);

    FGameplayEffectSpecHandle Spec = SourceASC->MakeOutgoingSpec(DamageEffect, 1.f, Context);

    if (Spec.IsValid())
    {
        Spec.Data->SetSetByCallerMagnitude(WooSaGameplayTags::SetByCaller_AdditionalDamage, DamageMultiplier);
        SourceASC->ApplyGameplayEffectSpecToTarget(*Spec.Data.Get(), TargetASC);
    }

    FinishImpact(Target, Hit);
}

void AWooSaProjectileBase::FinishImpact(AActor* HitActor, const FHitResult& Hit)
{
    if (ImpactEffect)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactEffect, Hit.ImpactPoint, Hit.ImpactNormal.Rotation());
    }

    OnProjectileImpact(HitActor, Hit);

    Destroy();
}