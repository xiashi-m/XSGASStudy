// Fill out your copyright notice in the Description page of Project Settings.


#include "XSCharacterBase.h"

#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Net/UnrealNetwork.h"
#include "XSGASStudy/XSGameplayTags.h"
#include "XSGASStudy/ASC/Core/XSAbilitySystemComponent.h"


// Sets default values
AXSCharacterBase::AXSCharacterBase()
{
	PrimaryActorTick.bCanEverTick = false;
	
	const FXSGameplayTags& GameplayTags = FXSGameplayTags::Get();
	
	Weapon = CreateDefaultSubobject<UStaticMeshComponent>("Weapon");
	Weapon->SetupAttachment(GetMesh(), FName("WeaponSocket"));
	
	DebuffNiagaraComponent = CreateDefaultSubobject<UDebuffNiagaraComponent>("DebuffNiagaraComponent");
	DebuffNiagaraComponent->SetupAttachment(GetRootComponent());
	
	BaseWalkSpeed = 250.f;
}

void AXSCharacterBase::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AXSCharacterBase, bIsBeingShocked);
	DOREPLIFETIME(AXSCharacterBase, bIsStunned);
}

UAbilitySystemComponent* AXSCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}


int32 AXSCharacterBase::GetLevel_Implementation()
{
	return CharacterLevel;
}

FVector AXSCharacterBase::GetCombatSocketLocation_Implementation(const FGameplayTag& MontageTag)
{
	const FXSGameplayTags& GameplayTags = FXSGameplayTags::Get();
		
	if (MontageTag.MatchesTagExact(GameplayTags.Montage_Attack_WeaponLaunch))
	{
		return GetMesh()->GetSocketLocation(WeaponLaunchSocketName);
	}
	if (MontageTag.MatchesTagExact(GameplayTags.Montage_Attack_Weapon))
	{
		return GetMesh()->GetSocketLocation(WeaponSocketName);
	}
	if (MontageTag.MatchesTagExact(GameplayTags.Montage_Attack_1))
	{
		return GetMesh()->GetSocketLocation(Attack1SocketName);
	}
	if (MontageTag.MatchesTagExact(GameplayTags.Montage_Attack_2))
	{
		return GetMesh()->GetSocketLocation(Attack2SocketName);
	}
	if (MontageTag.MatchesTagExact(GameplayTags.Montage_Attack_3))
	{
		return GetMesh()->GetSocketLocation(Attack3SocketName);
	}
	return FVector();
}

void AXSCharacterBase::Die()
{
	if (Weapon)
	{
		Weapon->DetachFromComponent(FDetachmentTransformRules(EDetachmentRule::KeepWorld,  true));
	}
	
	MulticastHandleDeath();
}

UAnimMontage* AXSCharacterBase::GetHitReactMontage_Implementation()
{
	return HitReactMontage;
}

TArray<FTaggedMontage> AXSCharacterBase::GetAttackMontages_Implementation()
{
	return AttackMontages;
}

AActor* AXSCharacterBase::GetAvatar_Implementation()
{
	return this;;
}

ECharacterClass AXSCharacterBase::GetCharacterClass_Implementation()
{
	return CharacterClass;
}

bool AXSCharacterBase::IsDead_Implementation() const
{
	return bDead;
}

FOnASCRegistered AXSCharacterBase::GetOnASCRegisteredDelegate()
{
	return OnAscRegistered;
}

FOnDeathSignature& AXSCharacterBase::GetOnDeathDelegate()
{
	return OnDeath;
}

UStaticMeshComponent* AXSCharacterBase::GetWeapon_Implementation()
{
	return Weapon;
}

void AXSCharacterBase::SetIsBeingShocked_Implementation(bool bInShock)
{
	bIsBeingShocked = bInShock;
}

bool AXSCharacterBase::IsBeingShocked_Implementation() const
{
	return bIsBeingShocked;
}

void AXSCharacterBase::OnRep_Stunned()
{
}

void AXSCharacterBase::StunTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	bIsStunned = NewCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bIsStunned ? 0.f : BaseWalkSpeed;
}

// Called when the game starts or when spawned
void AXSCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void AXSCharacterBase::XSInitAbilityActorInfo()
{
}


void AXSCharacterBase::ApplyEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass, float Level) const
{
	check(IsValid(GetAbilitySystemComponent()));
	check(GameplayEffectClass);
	FGameplayEffectContextHandle ContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	ContextHandle.AddSourceObject(this);
	const FGameplayEffectSpecHandle SpecHandle = GetAbilitySystemComponent()->MakeOutgoingSpec(GameplayEffectClass, Level, ContextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), GetAbilitySystemComponent());
}

void AXSCharacterBase::InitializeDefaultAttributes() const
{
	ApplyEffectToSelf(DefaultPrimaryAttributes, 1.f);
	ApplyEffectToSelf(DefaultSecondaryAttributes, 1.f);
	ApplyEffectToSelf(DefaultVitalAttributes, 1.f);
}

void AXSCharacterBase::AddCharacterAbilities()
{
	UXSAbilitySystemComponent* XSASC = CastChecked<UXSAbilitySystemComponent>(AbilitySystemComponent);
	if (!HasAuthority()) return;

	XSASC->AddCharacterAbilities(StartupAbilities);
	XSASC->AddAndActivateCharacterPassiveAbilities(StartupPassiveAbilities);
}

void AXSCharacterBase::Dissolve()
{
	if (IsValid(DissolveMaterialInstance))
	{
		UMaterialInstanceDynamic* DynamicMatInst = UMaterialInstanceDynamic::Create( DissolveMaterialInstance, this);
		GetMesh()->SetMaterial(0, DynamicMatInst);
		StartDissolveTimeline(DynamicMatInst);
	}
	if (IsValid( WeaponDissolveMaterialInstance))
	{
		if (Weapon)
		{
			UMaterialInstanceDynamic* DynamicMatInst = UMaterialInstanceDynamic::Create( WeaponDissolveMaterialInstance, this);
			Weapon->SetMaterial( 0, DynamicMatInst);
			StartWeaponDissolveTimeline(DynamicMatInst);
		}
		
	}
}

void AXSCharacterBase::MulticastHandleDeath_Implementation()
{
	if (Weapon)
	{
		Weapon->SetSimulatePhysics(true);
		Weapon->SetEnableGravity(true);
		Weapon->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	}
	
	// Weapon->AddImpulse(DeathImpulse * 0.1f, NAME_None, true);
	
	GetMesh()->SetSimulatePhysics(true);
	GetMesh()->SetEnableGravity(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	// GetMesh()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	// GetMesh()->AddImpulse(DeathImpulse, NAME_None, true);

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	// GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	// 溶解
	Dissolve();
	bDead = true;
	
	DeadEvent();
	
	// 广播死亡事件,用于注销Niagara组件（Debuff）
	OnDeath.Broadcast(this);
}


