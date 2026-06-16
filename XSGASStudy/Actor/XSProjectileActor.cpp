// Fill out your copyright notice in the Description page of Project Settings.


#include "XSProjectileActor.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "XSGASStudy/XSGASFunctionLibrary.h"
#include "XSGASStudy/Interface/EnemyInterface.h"


// Sets default values
AXSProjectileActor::AXSProjectileActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	bReplicates = true;
}

// Called when the game starts or when spawned
void AXSProjectileActor::BeginPlay()
{
	Super::BeginPlay();
	
}

void AXSProjectileActor::ProjectileOverlap(AActor* OtherActor)
{
	if (!OtherActor->Implements<UEnemyInterface>()) return;
	
	if (HasAuthority())
	{
		if (UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor))
		{
			// TargetASC->ApplyGameplayEffectSpecToSelf(*DamageEffectSpecHandle.Data.Get());
			DamageEffectParams.TargetAbilitySystemComponent = TargetASC;
			UXSGASFunctionLibrary::ApplyDamageEffect(DamageEffectParams);
		}
		
	}
}


