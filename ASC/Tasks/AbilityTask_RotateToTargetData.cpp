// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilityTask_RotateToTargetData.h"

#include "GameFramework/Character.h"

UAbilityTask_RotateToTargetData::UAbilityTask_RotateToTargetData()
{
	bTickingTask = true;
}

UAbilityTask_RotateToTargetData* UAbilityTask_RotateToTargetData::RotateToTargetData(UGameplayAbility* OwningAbility, FVector TargetLocation, float Duration,
                                                                                     bool bUseControllerRotation)
{
	UAbilityTask_RotateToTargetData* MyTask = NewAbilityTask<UAbilityTask_RotateToTargetData>(OwningAbility);

	MyTask->CachedTargetLocation = TargetLocation;
	MyTask->RotateDuration = FMath::Max(Duration, 0.01f);
	MyTask->bRotateController = bUseControllerRotation;

	return MyTask;
}

void UAbilityTask_RotateToTargetData::Activate()
{
	Super::Activate();
	
	AvatarActor = GetAvatarActor();

	if (!AvatarActor || !ShouldRunRotation())
	{
		EndTask();
		return;
	}

	Character = Cast<ACharacter>(AvatarActor);

	if (!InitRotation())
	{
		EndTask();
		return;
	}

	bShouldRotate = true;
	ElapsedTime = 0.f;
}

void UAbilityTask_RotateToTargetData::TickTask(float DeltaTime)
{
	Super::TickTask(DeltaTime);

	if (!bShouldRotate || !AvatarActor)
	{
		EndTask();
		return;
	}

	ElapsedTime += DeltaTime;

	const float Alpha = FMath::Clamp(ElapsedTime / RotateDuration, 0.f, 1.f);

	const FQuat StartQuat = StartRotation.Quaternion();
	const FQuat TargetQuat = TargetRotation.Quaternion();

	const FRotator NewRotation = FQuat::Slerp(StartQuat, TargetQuat, Alpha).Rotator();

	ApplyRotation(NewRotation);

	if (Alpha >= 1.f)
	{
		ApplyRotation(TargetRotation);

		if (AvatarActor->HasAuthority())
		{
			// 服务器强制更新网络旋转。
			AvatarActor->ForceNetUpdate();
		}

		// 旋转完成。
		if (ShouldBroadcastAbilityTaskDelegates())
		{
			OnFinished.Broadcast();
		}

		EndTask();
	}
}

bool UAbilityTask_RotateToTargetData::InitRotation()
{
	// if (!CachedTargetData.IsValid(0))
	// {
	// 	return false;
	// }
	//
	// const FGameplayAbilityTargetData* Data = CachedTargetData.Get(0);
	// if (!Data)
	// {
	// 	return false;
	// }
	//
	// const FHitResult* HitResult = Data->GetHitResult();
	// if (!HitResult)
	// {
	// 	return false;
	// }
	
	

	const FVector ActorLocation = AvatarActor->GetActorLocation();

	// FVector TargetLocation = HitResult->ImpactPoint;

	FVector TargetLocation = CachedTargetLocation;
	
	// if (TargetLocation.IsNearlyZero())
	// {
	// 	TargetLocation = HitResult->Location;
	// }

	FVector Direction = TargetLocation - ActorLocation;
	Direction.Z = 0.f;

	if (Direction.IsNearlyZero())
	{
		return false;
	}

	StartRotation = AvatarActor->GetActorRotation();

	TargetRotation = Direction.Rotation();
	TargetRotation.Pitch = 0.f;
	TargetRotation.Roll = 0.f;

	return true;
}

bool UAbilityTask_RotateToTargetData::ShouldRunRotation() const
{
	if (!Ability)
	{
		return false;
	}

	const FGameplayAbilityActorInfo* ActorInfo = Ability->GetCurrentActorInfo();
	if (!ActorInfo)
	{
		return false;
	}

	// 只让服务器和本地控制端执行。
	// 服务器负责最终权威结果。
	// 本地控制端负责预测表现。
	return ActorInfo->IsNetAuthority() || ActorInfo->IsLocallyControlled();
}

void UAbilityTask_RotateToTargetData::ApplyRotation(const FRotator& NewRotation)
{
	if (!AvatarActor)
	{
		return;
	}

	if (bRotateController && Character && Character->GetController())
	{
		Character->GetController()->SetControlRotation(NewRotation);
	}

	AvatarActor->SetActorRotation(NewRotation);
}


