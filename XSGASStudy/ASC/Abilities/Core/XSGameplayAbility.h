// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "XSGameplayAbility.generated.h"

/**
 * 
 */
UCLASS()
class XSGASSTUDY_API UXSGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, Category="XS|Input")
	FGameplayTag StartupInputTag;


	virtual FString GetDescription(int32 Level);
	virtual FString GetNextLevelDescription(int32 Level);
	static FString GetLockedDescription(int32 Level);
	float GetManaCost(float InLevel) const;
	float GetCooldown(float InLevel) const;
};
