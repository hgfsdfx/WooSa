#include "WooSaTypes/WooSaStructTypes.h"
#include "AbilitySystem/Abilities/WooSaGameplayAbility.h"

bool FWooSaAbilitySet::IsValid() const
{
	return InputTag.IsValid() && AbilityToGrant;
}