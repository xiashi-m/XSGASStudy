// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Core/XSWidgetController.h"
#include "XSGASStudy/XSGameplayTags.h"
#include "SkillMenuWidgetController.generated.h"

struct FSelectedAbility
{
	FGameplayTag Ability = FGameplayTag();
	FGameplayTag Status = FGameplayTag();
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FSkillSlotSelectedSignature, bool, bSpendPointsButtonEnabled, bool, bEquipButtonEnabled, FString, DescriptionString, FString, NextLevelDescriptionString);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWaitForEquipSelectionSignature, const FGameplayTag&, AbilityType);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSkillSlotReassignedSignature, const FGameplayTag&, AbilityTag);

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class XSGASSTUDY_API USkillMenuWidgetController : public UXSWidgetController
{
	GENERATED_BODY()
	
public:
	virtual void BroadcastInitialValues() override;
	virtual void BindCallbacksToDependencies() override;
	
	
	
	UPROPERTY(BlueprintAssignable)
	FOnPlayerStatChangedSignature OnUISpellPointsChanged;
	
	UPROPERTY(BlueprintAssignable)
	FSkillSlotSelectedSignature OnUISkillSlotSelectedDelegate;
	
	UPROPERTY(BlueprintAssignable)
	FWaitForEquipSelectionSignature StopWaitingForEquipDelegate;
	
	UPROPERTY(BlueprintAssignable)
	FWaitForEquipSelectionSignature OnUIWaitForEquipDelegate;
	
	UPROPERTY(BlueprintAssignable)
	FSkillSlotReassignedSignature OnUISkillSlotReassignedDelegate;
	
	UFUNCTION(BlueprintCallable)
	void SkillSlotRowSelected(const FGameplayTag& AbilityTag);
	
	UFUNCTION(BlueprintCallable)
	void SpendPointButtonPressed();
	
	UFUNCTION(BlueprintCallable)
	void EquipButtonPressed();
	
	UFUNCTION(BlueprintCallable)
	void SkillBarSlotPressed(const FGameplayTag& SlotTag, const FGameplayTag& AbilityType);
	
	UFUNCTION(BlueprintCallable)
	void SkillSlotDeselect();
	
	void OnAbilityEquipped(const FGameplayTag& AbilityTag, const FGameplayTag& Status, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot);
	
private:
	int32 CurrentSkillPoints = 0;
	bool bWaitingForEquipSelection = false;
	FGameplayTag SelectedSlot;
	FSelectedAbility SelectedAbility = { FXSGameplayTags::Get().Abilities_None,  FXSGameplayTags::Get().Abilities_Status_Locked };
	static void ShouldEnableButtons(const FGameplayTag& AbilityStatus, int32 SkillPoints, bool& bShouldEnableSkillPointsButton, bool& bShouldEnableEquipButton);
};
