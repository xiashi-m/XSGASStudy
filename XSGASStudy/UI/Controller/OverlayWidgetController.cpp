// Fill out your copyright notice in the Description page of Project Settings.


#include "OverlayWidgetController.h"

#include "XSGASStudy/XSGameplayTags.h"

void UOverlayWidgetController::BroadcastInitialValues()
{
	Super::BroadcastInitialValues();
	
	OnUIHealthChanged.Broadcast(GetXSAS()->GetHealth());
	OnUIManaChanged.Broadcast(GetXSAS()->GetMana());
	OnUIMaxHealthChanged.Broadcast(GetXSAS()->GetMaxHealth());
	OnUIMaxManaChanged.Broadcast(GetXSAS()->GetMaxMana());	
}

void UOverlayWidgetController::BindCallbacksToDependencies()
{
	Super::BindCallbacksToDependencies();
	
	OnUIPlayerLevelChangedDelegate.Broadcast(GetXSPS()->GetPlayerLevel());
	GetXSPS()->OnXPChangedDelegate.AddUObject(this, &UOverlayWidgetController::OnXPChanged);
	GetXSPS()->OnLevelChangedDelegate.AddLambda(
		[this](int32 NewLevel)
		{
			OnUIPlayerLevelChangedDelegate.Broadcast(NewLevel);
		}
	);
	
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetXSAS()->GetHealthAttribute()).AddUObject(this, &UOverlayWidgetController::HealthChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetXSAS()->GetManaAttribute()).AddUObject(this, &UOverlayWidgetController::ManaChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetXSAS()->GetMaxHealthAttribute()).AddUObject(this, &UOverlayWidgetController::MaxHealthChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(GetXSAS()->GetMaxManaAttribute()).AddUObject(this, &UOverlayWidgetController::MaxManaChanged);

	if (GetXSASC())
	{
		GetXSASC()->AbilityEquipped.AddUObject(this, &UOverlayWidgetController::OnAbilityEquipped);
		if (GetXSASC()->bStartupAbilitiesGiven)
		{
			
			BroadcastAbilityInfo();
		}
		else
		{
			GetXSASC()->AbilitiesGivenDelegate.AddUObject(this, &UOverlayWidgetController::BroadcastAbilityInfo);
		}
		
		
		if (GetXSASC()) GetXSASC()->OnEffectAssetTagsDelegate.AddUObject(this, &UOverlayWidgetController::OnEffectMessageTagsApplied);
	}
	
}

void UOverlayWidgetController::BroadcastInitialMetaValues()
{
	OnUIPlayerLevelChangedDelegate.Broadcast(GetXSPS()->GetPlayerLevel());
	OnUIXPPercentChangedDelegate.Broadcast(0.f);
}

void UOverlayWidgetController::BroadInitAbilityBarInfo()
{
	BroadcastAbilityInfo();
}

void UOverlayWidgetController::OnAbilityEquipped(const FGameplayTag& AbilityTag, const FGameplayTag& Status, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot) const
{
	const FXSGameplayTags& GameplayTags = FXSGameplayTags::Get();
	
	FXSAbilityInfo LastSlotInfo;
	LastSlotInfo.StatusTag = GameplayTags.Abilities_Status_Unlocked;
	LastSlotInfo.InputTag = PreviousSlot;
	LastSlotInfo.AbilityTag = GameplayTags.Abilities_None;
	// Broadcast empty info if PreviousSlot is a valid slot. Only if equipping an already-equipped spell
	UIAbilityInfoDelegate.Broadcast(LastSlotInfo);

	FXSAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(AbilityTag);
	Info.StatusTag = Status;
	Info.InputTag = Slot;
	UIAbilityInfoDelegate.Broadcast(Info);
}

void UOverlayWidgetController::HealthChanged(const FOnAttributeChangeData& Data)
{
	OnUIHealthChanged.Broadcast(Data.NewValue);
}

void UOverlayWidgetController::ManaChanged(const FOnAttributeChangeData& Data)
{
	OnUIManaChanged.Broadcast(Data.NewValue);
}

void UOverlayWidgetController::MaxHealthChanged(const FOnAttributeChangeData& Data)
{
	OnUIMaxHealthChanged.Broadcast(Data.NewValue);
}

void UOverlayWidgetController::MaxManaChanged(const FOnAttributeChangeData& Data)
{
	OnUIMaxManaChanged.Broadcast(Data.NewValue);
}

void UOverlayWidgetController::OnXPChanged(int32 NewXP) 
{

	const ULevelUpInfo* LevelUpInfo = GetXSPS()->LevelUpInfo;
	checkf(LevelUpInfo, TEXT("Unabled to find LevelUpInfo. Please fill out XSPlayerState Blueprint"));

	const int32 Level = LevelUpInfo->FindLevelForXP(NewXP);
	const int32 MaxLevel = LevelUpInfo->LevelUpInformation.Num();

	if (Level <= MaxLevel && Level > 0)
	{
		const int32 LevelUpRequirement = LevelUpInfo->LevelUpInformation[Level].LevelUpRequirement;
		const int32 PreviousLevelUpRequirement = LevelUpInfo->LevelUpInformation[Level - 1].LevelUpRequirement;

		const int32 DeltaLevelRequirement = LevelUpRequirement - PreviousLevelUpRequirement;
		const int32 XPForThisLevel = NewXP - PreviousLevelUpRequirement;

		const float XPBarPercent = static_cast<float>(XPForThisLevel) / static_cast<float>(DeltaLevelRequirement);

		OnUIXPPercentChangedDelegate.Broadcast(XPBarPercent);
	}
}

void UOverlayWidgetController::OnEffectMessageTagsApplied(const FGameplayTagContainer& AssetTags)
{
	for (const FGameplayTag& Tag : AssetTags)
	{
		FGameplayTag MessageTag = FGameplayTag::RequestGameplayTag(FName("Message"));
		if (Tag.MatchesTag(MessageTag))
		{
			FEffectMessageRow Row = MessageWidgetMessages->FindEffectRowByTag(Tag);
			
			OnUIMessageWidgetDelegate.Broadcast(Row);
		}
	}
}
