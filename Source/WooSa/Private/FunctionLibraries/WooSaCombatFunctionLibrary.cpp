#include "FunctionLibraries/WooSaCombatFunctionLibrary.h"
#include "Characters/BaseCharacter.h"
#include "Characters/EnemyCharacter.h"
#include "AbilitySystem/WooSaAbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "Engine/World.h"
#include "Engine/OverlapResult.h"
#include "WooSaGameplayTags.h"

int32 UWooSaCombatFunctionLibrary::ApplyAreaDamageToEnemies(ABaseCharacter* DamageSource, FVector Origin, float Radius, float DamageMultiplier, TSubclassOf<UGameplayEffect> DamageEffect)
{
    if (!IsValid(DamageSource) || !DamageSource->HasAuthority() || !DamageEffect || Radius <= 0.f || DamageMultiplier <= 0.f)
    {
        return 0;
    }

    UWorld* World = DamageSource->GetWorld();
    UWooSaAbilitySystemComponent* SourceASC = DamageSource->GetWooSaAbilitySystemComponent();
    if (!World || !IsValid(SourceASC))
    {
        return 0;
    }

    TArray<FOverlapResult> OverlapResults;

    FCollisionObjectQueryParams ObjectQuery;
    ObjectQuery.AddObjectTypesToQuery(ECC_Pawn);

    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(DamageSource);

    World->OverlapMultiByObjectType(OverlapResults, Origin, FQuat::Identity, ObjectQuery, FCollisionShape::MakeSphere(Radius), QueryParams);

    TSet<AEnemyCharacter*> HitEnemies;

    for (const FOverlapResult& Result : OverlapResults)
    {
        AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(Result.GetActor());

        if (!IsValid(Enemy) || HitEnemies.Contains(Enemy))
        {
            continue;
        }

        UWooSaAbilitySystemComponent* TargetASC = Enemy->GetWooSaAbilitySystemComponent();
        if (!IsValid(TargetASC))
        {
            continue;
        }

        if (TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Dead))
        {
            continue;
        }

        if (TargetASC->HasMatchingGameplayTag(WooSaGameplayTags::Shared_Status_Invincible))
        {
            continue;
        }

        FGameplayEffectContextHandle Context = SourceASC->MakeEffectContext();

        Context.AddOrigin(Origin);

        FGameplayEffectSpecHandle Spec = SourceASC->MakeOutgoingSpec(DamageEffect, 1.f, Context);
        if (!Spec.IsValid())
        {
            continue;
        }

        Spec.Data->SetSetByCallerMagnitude(WooSaGameplayTags::SetByCaller_AdditionalDamage, DamageMultiplier);

        SourceASC->ApplyGameplayEffectSpecToTarget(*Spec.Data.Get(), TargetASC);

        HitEnemies.Add(Enemy);
    }

    return HitEnemies.Num();
}