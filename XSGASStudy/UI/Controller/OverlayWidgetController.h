// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Core/XSWidgetController.h"
#include "XSGASStudy/Types/XSEffectMessages.h"
#include "XSGASStudy/ASC/Data/AbilityInfo.h"
#include "OverlayWidgetController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAttributeChangedSignature, float, NewValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMessageWidgetSignature, FEffectMessageRow, MessageRow);


UCLASS(Blueprintable, BlueprintType)
class XSGASSTUDY_API UOverlayWidgetController : public UXSWidgetController
{
	GENERATED_BODY()
	
public:
	virtual void BroadcastInitialValues() override;
	virtual void BindCallbacksToDependencies() override;
	UFUNCTION(BlueprintCallable, Category = "XS|Widget")
	virtual void BroadcastInitialMetaValues();
	
	UPROPERTY(BlueprintAssignable, Category = "XS|Attribute")
	FOnAttributeChangedSignature OnUIHealthChanged;
	
	UPROPERTY(BlueprintAssignable, Category = "XS|Attribute")
	FOnAttributeChangedSignature OnUIManaChanged;
	
	UPROPERTY(BlueprintAssignable, Category = "XS|Attribute")
	FOnAttributeChangedSignature OnUIMaxHealthChanged;
	
	UPROPERTY(BlueprintAssignable, Category = "XS|Attribute")
	FOnAttributeChangedSignature OnUIMaxManaChanged;
	
	UPROPERTY(BlueprintAssignable, Category = "XS|Message")
	FMessageWidgetSignature OnUIMessageWidgetDelegate;
	
	UPROPERTY(BlueprintAssignable, Category="GAS|XP")
	FOnAttributeChangedSignature OnUIXPPercentChangedDelegate;

	UPROPERTY(BlueprintAssignable, Category="GAS|Level")
	FOnPlayerStatChangedSignature OnUIPlayerLevelChangedDelegate;
	
	UFUNCTION(BlueprintCallable, Category = "XS|AbilityInfo")
	void BroadInitAbilityBarInfo();
	
	void OnAbilityEquipped(const FGameplayTag& AbilityTag, const FGameplayTag& Status, const FGameplayTag& Slot, const FGameplayTag& PreviousSlot) const;
	
protected:
	void HealthChanged(const FOnAttributeChangeData& Data);
	void ManaChanged(const FOnAttributeChangeData& Data);
	void MaxHealthChanged(const FOnAttributeChangeData& Data);
	void MaxManaChanged(const FOnAttributeChangeData& Data);
	
	void OnXPChanged(int32 NewXP);
	
	void OnEffectMessageTagsApplied(const FGameplayTagContainer& AssetTags);
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "XS|Widget Data")
	TObjectPtr<UXSEffectMessages> MessageWidgetMessages;
	
	
	
private:
	

	
};
