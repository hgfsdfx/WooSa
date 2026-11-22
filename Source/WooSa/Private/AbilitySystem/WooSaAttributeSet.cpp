// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/WooSaAttributeSet.h"

UWooSaAttributeSet::UWooSaAttributeSet()
{
	InitCurrentHealth(1.f);
	InitMaxHealth(1.f);
	InitCurrentTalismans(1.f);
	InitMaxTalismans(1.f);
    InitCurrentPotion(1.f);
	InitMaxPotion(1.f);
	InitAttackPower(1.f);
	InitDefensePower(1.f);
}