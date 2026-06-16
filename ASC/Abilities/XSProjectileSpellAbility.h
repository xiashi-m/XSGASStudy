// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Core/XSDamageGameplayAbility.h"
#include "Core/XSGameplayAbility.h"
#include "XSGASStudy/Actor/XSProjectileActor.h"
#include "XSProjectileSpellAbility.generated.h"

/**
 * 
 */
UCLASS()
class XSGASSTUDY_API UXSProjectileSpellAbility : public UXSDamageGameplayAbility
{
	GENERATED_BODY()
	
protected:

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	UFUNCTION(BlueprintCallable, Category = "XS|Projectile")
	void SpawnProjectile(const FVector& ProjectileTargetLocation);
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<AXSProjectileActor> ProjectileActorClass;
	

	UPROPERTY(EditDefaultsOnly)
	int32 NumProjectiles = 5;
	
};
