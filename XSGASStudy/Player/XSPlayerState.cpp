// Fill out your copyright notice in the Description page of Project Settings.


#include "XSPlayerState.h"

#include "Net/UnrealNetwork.h"

AXSPlayerState::AXSPlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UXSAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UXSAttributeSet>("AttributeSet");
	
	SetNetUpdateFrequency(100.f);
}

UAbilitySystemComponent* AXSPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AXSPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AXSPlayerState, Level);
	DOREPLIFETIME(AXSPlayerState, XP);
	DOREPLIFETIME(AXSPlayerState, AttributePoints);
	DOREPLIFETIME(AXSPlayerState, SkillPoints);
}

void AXSPlayerState::AddToXP(int32 InXP)
{
	XP += InXP;
	OnXPChangedDelegate.Broadcast(XP);
}

void AXSPlayerState::AddToLevel(int32 InLevel)
{
	Level += InLevel;
	OnLevelChangedDelegate.Broadcast(Level);
}

void AXSPlayerState::AddToAttributePoints(int32 InPoints)
{
	AttributePoints += InPoints;
	OnAttributePointsChangedDelegate.Broadcast(AttributePoints);
}

void AXSPlayerState::AddToSkillPoints(int32 InSkillPoints)
{
	SkillPoints += InSkillPoints;
	OnSkillPointsChangedDelegate.Broadcast(SkillPoints);
}

void AXSPlayerState::SetXP(int32 InXP)
{
	XP = InXP;
	OnXPChangedDelegate.Broadcast(XP);
}

void AXSPlayerState::SetLevel(int32 InLevel)
{
	Level = InLevel;
	OnLevelChangedDelegate.Broadcast(Level);
}

void AXSPlayerState::OnRep_Level(int32 OldLevel)
{
	OnLevelChangedDelegate.Broadcast(Level);
}

void AXSPlayerState::OnRep_XP(int32 OldXP)
{
	OnXPChangedDelegate.Broadcast(XP);
}

void AXSPlayerState::OnRep_AttributePoints(int32 OldAttributePoints)
{
	OnAttributePointsChangedDelegate.Broadcast(AttributePoints);
}

void AXSPlayerState::OnRep_SkillPoints(int32 OldSkillPoints)
{
	OnSkillPointsChangedDelegate.Broadcast(SkillPoints);
}
