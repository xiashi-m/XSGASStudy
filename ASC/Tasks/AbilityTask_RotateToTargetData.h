// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "AbilityTask_RotateToTargetData.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FRotateToTargetDataDelegate);

/**
 * 
 */
UCLASS()
class XSGASSTUDY_API UAbilityTask_RotateToTargetData : public UAbilityTask
{
	GENERATED_BODY()
	
public:

	UAbilityTask_RotateToTargetData();

	UPROPERTY(BlueprintAssignable)
	FRotateToTargetDataDelegate OnFinished;

	UFUNCTION(BlueprintCallable, Category="Ability|Tasks",
		meta=(DisplayName="XSGAS Rotate To Target Data Sync",
		HidePin="OwningAbility",
		DefaultToSelf="OwningAbility",
		BlueprintInternalUseOnly="true"))
	static UAbilityTask_RotateToTargetData* RotateToTargetData(
		UGameplayAbility* OwningAbility,
		FVector TargetLocation,
		float Duration = 0.15f,
		bool bUseControllerRotation = false
	);

	virtual void Activate() override;
	virtual void TickTask(float DeltaTime) override;

private:

	
	FVector CachedTargetLocation;

	UPROPERTY()
	TObjectPtr<AActor> AvatarActor;

	UPROPERTY()
	TObjectPtr<ACharacter> Character;

	float RotateDuration = 0.15f;
	// 经过时间
	float ElapsedTime = 0.f;

	bool bRotateController = false;
	bool bShouldRotate = false;

	FRotator StartRotation;
	FRotator TargetRotation;

	bool InitRotation();
	bool ShouldRunRotation() const;
	void ApplyRotation(const FRotator& NewRotation);
};
