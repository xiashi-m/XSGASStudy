// Fill out your copyright notice in the Description page of Project Settings.


#include "XSProjectileSpellAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "XSGASStudy/XSGameplayTags.h"
#include "XSGASStudy/Interface/CombatInterface.h"

void UXSProjectileSpellAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                                const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	
}

void UXSProjectileSpellAbility::SpawnProjectile(const FVector& ProjectileTargetLocation)
{
	// 只在服务器端生成炮弹
	if (!HasAuthority(&CurrentActivationInfo))
	{
		return;
	}
	
	ICombatInterface* CombatInterface = Cast<ICombatInterface>(GetAvatarActorFromActorInfo());
	
	const FXSGameplayTags GameplayTags = FXSGameplayTags::Get();
	
	if (CombatInterface)
	{
	
		const FVector SocketLocation = ICombatInterface::Execute_GetCombatSocketLocation(GetAvatarActorFromActorInfo(), GameplayTags.Montage_Attack_WeaponLaunch);
		FRotator Rotation = (ProjectileTargetLocation - SocketLocation).Rotation();
		
		FTransform SpawnTransform;
		SpawnTransform.SetLocation(SocketLocation);
		SpawnTransform.SetRotation(Rotation.Quaternion());
	
		
		AXSProjectileActor* Projectile = GetWorld()->SpawnActorDeferred<AXSProjectileActor>(
			ProjectileActorClass,
			SpawnTransform,
			GetOwningActorFromActorInfo(),
			Cast<APawn>(GetOwningActorFromActorInfo()),
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn);

		// Projectile->DamageEffectParams = MakeDamageEffectParamsFromClassDefaults();
		const UAbilitySystemComponent* SourceASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetAvatarActorFromActorInfo());
		const FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DamageEffectClass, GetAbilityLevel(), SourceASC->MakeEffectContext());
		
		
		
		Projectile->DamageEffectParams = MakeDamageEffectParamsFromClassDefaults();
	
		
		Projectile->FinishSpawning(SpawnTransform);
	}
}
