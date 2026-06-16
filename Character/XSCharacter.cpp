// Fill out your copyright notice in the Description page of Project Settings.


#include "XSCharacter.h"

#include "Particles/ParticleSystemComponent.h"
#include "XSGASStudy/Player/XSPlayerController.h"
#include "XSGASStudy/Player/XSPlayerState.h"
#include "XSGASStudy/UI/HUD/XSHUD.h"


// Sets default values
AXSCharacter::AXSCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	LevelUpParticleSystemComponent = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("LevelUpParticleSystemComponent"));
	LevelUpParticleSystemComponent->SetupAttachment(GetRootComponent());
	LevelUpParticleSystemComponent->bAutoActivate = false;
}

void AXSCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	XSInitAbilityActorInfo();
	
	AddCharacterAbilities();
}

void AXSCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	
	XSInitAbilityActorInfo();
}

bool AXSCharacter::PlayerIsDead_Implementation() const
{
	return bDead;
}

void AXSCharacter::AddToXP_Implementation(int32 InXP)
{
	AXSPlayerState* XSPlayerState = GetPlayerState<AXSPlayerState>();
	check(XSPlayerState);
	XSPlayerState->AddToXP(InXP);
}

void AXSCharacter::LevelUpAction_Implementation()
{
	MulticastLevelUpParticles();
}

int32 AXSCharacter::GetXP_Implementation() const
{
	const AXSPlayerState* XSPlayerState = GetPlayerState<AXSPlayerState>();
	check(XSPlayerState);
	return XSPlayerState->GetXP();
}

int32 AXSCharacter::FindLevelForXP_Implementation(int32 InXP) const
{
	const AXSPlayerState* AuraPlayerState = GetPlayerState<AXSPlayerState>();
	check(AuraPlayerState);
	return AuraPlayerState->LevelUpInfo->FindLevelForXP(InXP);
}

int32 AXSCharacter::GetAttributePointsReward_Implementation(int32 Level) const
{
	const AXSPlayerState* AuraPlayerState = GetPlayerState<AXSPlayerState>();
	check(AuraPlayerState);
	return AuraPlayerState->LevelUpInfo->LevelUpInformation[Level].AttributePointAward;
}

int32 AXSCharacter::GetSkillPointsReward_Implementation(int32 Level) const
{
	const AXSPlayerState* XSPlayerState = GetPlayerState<AXSPlayerState>();
	check(XSPlayerState);
	return XSPlayerState->LevelUpInfo->LevelUpInformation[Level].SkillPointAward;
}

void AXSCharacter::AddToPlayerLevel_Implementation(int32 InPlayerLevel)
{
	AXSPlayerState* XSPlayerState = GetPlayerState<AXSPlayerState>();
	check(XSPlayerState);
	XSPlayerState->AddToLevel(InPlayerLevel);
	
	if (UXSAbilitySystemComponent* XSASC = Cast<UXSAbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		XSASC->UpdateAbilityStatuses(XSPlayerState->GetPlayerLevel());
	}
}

void AXSCharacter::AddToAttributePoints_Implementation(int32 InAttributePoints)
{
	AXSPlayerState* XSPlayerState = GetPlayerState<AXSPlayerState>();
	check(XSPlayerState);
	XSPlayerState->AddToAttributePoints(InAttributePoints);
}

void AXSCharacter::AddToSkillPoints_Implementation(int32 InSkillPoints)
{
	AXSPlayerState* XSPlayerState = GetPlayerState<AXSPlayerState>();
	check(XSPlayerState);
	XSPlayerState->AddToSkillPoints(InSkillPoints);
}

int32 AXSCharacter::GetAttributePoints_Implementation() const
{
	AXSPlayerState* XSPlayerState = GetPlayerState<AXSPlayerState>();
	check(XSPlayerState);
	return XSPlayerState->GetAttributePoints();
}


// Called when the game starts or when spawned
void AXSCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AXSCharacter::XSInitAbilityActorInfo()
{
	AXSPlayerState* XSPlayerState = GetPlayerState<AXSPlayerState>();
	check(XSPlayerState);
	// if (!PlayerState) return;
	
	AbilitySystemComponent = XSPlayerState->GetAbilitySystemComponent();
	AttributeSet = XSPlayerState->GetAttributeSet();
	
	AbilitySystemComponent->InitAbilityActorInfo(XSPlayerState, this);
	
	Cast<UXSAbilitySystemComponent>(AbilitySystemComponent)->EffectActorInfoSet();
	
	AXSPlayerController* XSPlayerController = Cast<AXSPlayerController>(GetController());
	
	// ASC 注册委托，主要用于执行角色增减标签触发对用事件
	OnAscRegistered.Broadcast(AbilitySystemComponent);

	AbilitySystemComponent->RegisterGameplayTagEvent(FXSGameplayTags::Get().Debuff_Stun, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AXSCharacter::StunTagChanged);
	
	InitializeDefaultAttributes();
	
	if (XSPlayerController)
	{
		AXSHUD* XSHUD = Cast<AXSHUD>(XSPlayerController->GetHUD());
		if (XSHUD)
		{
			XSHUD->InitOverlay(XSPlayerController, XSPlayerState, AbilitySystemComponent, AttributeSet);
		}
	}
}

void AXSCharacter::MulticastLevelUpParticles_Implementation() const
{
	if (IsValid(LevelUpParticleSystemComponent))
	{
		// const FVector CameraLocation = TopDownCameraComponent->GetComponentLocation();
		// const FVector NiagaraSystemLocation = LevelUpParticleSystemComponent->GetComponentLocation();
		// const FRotator ToCameraRotation = (CameraLocation - NiagaraSystemLocation).Rotation();
		// LevelUpParticleSystemComponent->SetWorldRotation(ToCameraRotation);
		LevelUpParticleSystemComponent->Activate(true);
	}
}



