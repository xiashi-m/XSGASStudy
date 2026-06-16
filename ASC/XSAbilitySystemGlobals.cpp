// Fill out your copyright notice in the Description page of Project Settings.


#include "XSAbilitySystemGlobals.h"

#include "XSGASStudy/Types/XSGASTypes.h"

FGameplayEffectContext* UXSAbilitySystemGlobals::AllocGameplayEffectContext() const
{
	return new FXSGameplayEffectContext();
}
