// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "XSProjectileSpellAbility.h"
#include "XSFireBoltAbility.generated.h"

/**
 * 
 */
UCLASS()
class XSGASSTUDY_API UXSFireBoltAbility : public UXSProjectileSpellAbility
{
	GENERATED_BODY()
	
public:
	FString GetDescription(int32 Level) override;
	FString GetNextLevelDescription(int32 Level) override;
	
	UFUNCTION(BlueprintCallable)
	void SpawnProjectiles(const FVector& ProjectileTargetLocation, const FGameplayTag& SocketTag, bool bOverridePitch, float PitchOverride, AActor* HomingTarget);
	
private:
	// 炮弹的总扩散角度
	UPROPERTY(EditDefaultsOnly, Category = "XS|FireBolt")
	float ProjectileSpread = 90.f;

	
	
	// 追踪的"力气"大小
	UPROPERTY(EditDefaultsOnly, Category = "XS|FireBolt")
	float HomingAccelerationMin = 1600.f;

	UPROPERTY(EditDefaultsOnly, Category = "XS|FireBolt")
	float HomingAccelerationMax = 3200.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "FireBolt")
	bool bLaunchHomingProjectiles = true;
};
