#include "Projectiles/WooSaProjectileBase.h"
#include "Components/BoxComponent.h"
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

    CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
    SetRootComponent(CollisionBox);
    CollisionBox->InitBoxExtent(FVector(30.f, 50.f, 30.f));
    CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    CollisionBox->SetCollisionObjectType(ECC_GameTraceChannel1);
    CollisionBox->SetCollisionResponseToAllChannels(ECR_Ignore);
    CollisionBox->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
    CollisionBox->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
    CollisionBox->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Block);
    CollisionBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    CollisionBox->SetGenerateOverlapEvents(true);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->SetUpdatedComponent(CollisionBox);
	ProjectileMovement->InitialSpeed = 1800.f;
	ProjectileMovement->MaxSpeed = 1800.f;
	ProjectileMovement->Velocity = FVector::ForwardVector;
	ProjectileMovement->bInitialVelocityInLocalSpace = true;
	ProjectileMovement->ProjectileGravityScale = 0.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bSweepCollision = true;

	FlightEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("FlightEffect"));
	FlightEffect->SetupAttachment(CollisionBox);
}

void AWooSaProjectileBase::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    if (!CollisionBox)
    {
        return;
    }

    const AWooSaProjectileBase* DefaultProjectile = GetClass()->GetDefaultObject<AWooSaProjectileBase>();

    if (!DefaultProjectile || !DefaultProjectile->CollisionBox)
    {
        return;
    }

    FVector BoxExtent = DefaultProjectile->CollisionBox->GetUnscaledBoxExtent();
    const float WidthMultiplier = FMath::Max(CollisionWidthMultiplier, 0.1f);
    BoxExtent.Y *= WidthMultiplier;
    CollisionBox->SetBoxExtent(BoxExtent, true);

    if (FlightEffect && DefaultProjectile->FlightEffect)
    {
        FVector EffectScale = DefaultProjectile->FlightEffect->GetRelativeScale3D();
        EffectScale.Y *= WidthMultiplier;
        FlightEffect->SetRelativeScale3D(EffectScale);
    }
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

    CollisionBox->IgnoreActorWhenMoving(Source, true);

    TArray<AActor*> AttachedActors;

    Source->GetAttachedActors(AttachedActors);

    for (AActor* Attached : AttachedActors)
    {
        CollisionBox->IgnoreActorWhenMoving(Attached, true);
    }

    CollisionBox->OnComponentBeginOverlap.AddUniqueDynamic(this, &ThisClass::HandleOverlap);
    ProjectileMovement->OnProjectileStop.AddUniqueDynamic(this, &ThisClass::HandleStop);

    TArray<AActor*> Targets;

    CollisionBox->GetOverlappingActors(Targets, ABaseCharacter::StaticClass());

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

    if (HitActors.Contains(Target))
    {
        return;
    }

    UAbilitySystemComponent* SourceASC = Source->GetAbilitySystemComponent();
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

    if (TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Invincible))
    {
        bFinished = true;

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

    if (!Spec.IsValid())
    {
        return;
    }

    HitActors.Add(Target);

    if (MaxHitCount > 0 && HitActors.Num() >= MaxHitCount)
    {
        bFinished = true;
    }

    Spec.Data->SetSetByCallerMagnitude(WooSaGameplayTags::SetByCaller_AdditionalDamage, DamageMultiplier);
    SourceASC->ApplyGameplayEffectSpecToTarget(*Spec.Data.Get(), TargetASC);

    FinishImpact(Target, Hit);
}

void AWooSaProjectileBase::FinishImpact(AActor* HitActor, const FHitResult& Hit)
{
    if (ImpactEffect)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ImpactEffect, Hit.ImpactPoint, Hit.ImpactNormal.Rotation());
    }

    OnProjectileImpact(HitActor, Hit);

    if (bFinished)
    {
        Destroy();
    }
}