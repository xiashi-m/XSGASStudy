// Fill out your copyright notice in the Description page of Project Settings.


#include "XSFireBoltAbility.h"

#include "GameFramework/ProjectileMovementComponent.h"
#include "XSGASStudy/XSGameplayTags.h"
#include "XSGASStudy/XSGASFunctionLibrary.h"
#include "XSGASStudy/Interface/CombatInterface.h"

FString UXSFireBoltAbility::GetDescription(int32 Level)
{
	const int32 DamageValue = GetDamageByDamageType(Level);
	const float ManaCost = FMath::Abs(GetManaCost(Level));
	const float Cooldown = GetCooldown(Level);
	if (Level == 1)
	{
		return FString::Printf(TEXT(
			// Title
			"<Title>火球术</>\n\n"

			// Level
			"<Small>等级: </><Level>%d</>\n"
			// ManaCost
			"<Small>法力消耗: </><ManaCost>%.1f</>\n"
			// Cooldown
			"<Small>冷却时间: </><Cooldown>%.1f</>\n\n"
			
			"<Default>发射一个火球， "
			"爆炸时造成火伤害: </>"

			// Damage
			"<Damage>%d</><Default> 火伤害</>"),

			// Values
			Level,
			ManaCost,
			Cooldown,
			DamageValue);
	}
	else
	{
		return FString::Printf(TEXT(
			// Title
			"<Title>火球术</>\n\n"

			// Level
			"<Small>等级: </><Level>%d</>\n"
			// ManaCost
			"<Small>法力消耗: </><ManaCost>%.1f</>\n"
			// Cooldown
			"<Small>冷却时间: </><Cooldown>%.1f</>\n\n"

			
			"爆炸时造成火伤害: </>"

			// Damage
			"<Damage>%d</><Default> 火伤害</>"),

			// Values
			Level,
			ManaCost,
			Cooldown,
			DamageValue);
		
	}
}

FString UXSFireBoltAbility::GetNextLevelDescription(int32 Level)
{
	const int32 DamageValue = GetDamageByDamageType(Level);
	const float ManaCost = FMath::Abs(GetManaCost(Level));
	const float Cooldown = GetCooldown(Level);
	return FString::Printf(TEXT(
			// Title
			"<Title>下一个等级: </>\n\n"

			// Level
			"<Small>等级: </><Level>%d</>\n"
			// ManaCost
			"<Small>法力消耗: </><ManaCost>%.1f</>\n"
			// Cooldown
			"<Small>冷却时间: </><Cooldown>%.1f</>\n\n"

			
			"爆炸时造成火伤害: </>"

			// Damage
			"<Damage>%d</><Default> 火伤害</>"),

			// Values
			Level,
			ManaCost,
			Cooldown,
			DamageValue);
}

void UXSFireBoltAbility::SpawnProjectiles(const FVector& ProjectileTargetLocation, const FGameplayTag& SocketTag, bool bOverridePitch, float PitchOverride, AActor* HomingTarget)
{
	const bool bIsServer = GetAvatarActorFromActorInfo()->HasAuthority();
	if (!bIsServer) return;

	const FVector SocketLocation = ICombatInterface::Execute_GetCombatSocketLocation(GetAvatarActorFromActorInfo(),SocketTag);
	FRotator Rotation = (ProjectileTargetLocation - SocketLocation).Rotation();
	if (bOverridePitch) Rotation.Pitch = PitchOverride;
	
	const FVector Forward = Rotation.Vector();
	const int32 EffectiveNumProjectiles = FMath::Min(NumProjectiles, GetAbilityLevel());
	// 根据炮弹数量计算每个炮弹的角度
	TArray<FRotator> Rotations = UXSGASFunctionLibrary::EvenlySpacedRotators(Forward, FVector::UpVector, ProjectileSpread, EffectiveNumProjectiles);

	for (const FRotator& Rot : Rotations)
	{
		FTransform SpawnTransform;
		SpawnTransform.SetLocation(SocketLocation);
		SpawnTransform.SetRotation(Rot.Quaternion());

		AXSProjectileActor* Projectile = GetWorld()->SpawnActorDeferred<AXSProjectileActor>(
		ProjectileActorClass,
		SpawnTransform,
		GetOwningActorFromActorInfo(),
		Cast<APawn>(GetOwningActorFromActorInfo()),
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
	
		Projectile->DamageEffectParams = MakeDamageEffectParamsFromClassDefaults();
		
		
		Projectile->FinishSpawning(SpawnTransform);
		
		// 使用 FindComponentByClass 动态查找 ProjectileMovement 组件
		UProjectileMovementComponent* ProjectileMovement = Projectile->FindComponentByClass<UProjectileMovementComponent>();
        

		if (HomingTarget && HomingTarget->Implements<UEnemyInterface>())
		{
			ProjectileMovement->HomingTargetComponent = HomingTarget->GetRootComponent();

			if (ProjectileMovement->HomingTargetComponent == nullptr)
			{
				Projectile->HomingTargetSceneComponent = NewObject<USceneComponent>(USceneComponent::StaticClass());
				Projectile->HomingTargetSceneComponent->SetWorldLocation(ProjectileTargetLocation);
				ProjectileMovement ->HomingTargetComponent = Projectile->HomingTargetSceneComponent;
			}
		}
		else
		{
			Projectile->HomingTargetSceneComponent = NewObject<USceneComponent>(USceneComponent::StaticClass());
			Projectile->HomingTargetSceneComponent->SetWorldLocation(ProjectileTargetLocation);
			ProjectileMovement->HomingTargetComponent = Projectile->HomingTargetSceneComponent;
		}
		// ProjectileMovement->HomingAccelerationMagnitude = FMath::FRandRange(HomingAccelerationMin, HomingAccelerationMax);
		// // 可以追踪
		// ProjectileMovement->bIsHomingProjectile = bLaunchHomingProjectiles;
	}
}
