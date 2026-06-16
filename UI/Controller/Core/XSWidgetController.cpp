// Fill out your copyright notice in the Description page of Project Settings.


#include "XSWidgetController.h"

#include "XSGASStudy/ASC/Data/AbilityInfo.h"

void UXSWidgetController::SetWidgetControllerParams(const FWidgetControllerParams& WCParams)
{
	PlayerController = WCParams.PlayerController;
	PlayerState = WCParams.PlayerState;
	AbilitySystemComponent = WCParams.AbilitySystemComponent;
	AttributeSet = WCParams.AttributeSet;
}

void UXSWidgetController::BroadcastInitialValues()
{
}

void UXSWidgetController::BindCallbacksToDependencies()
{
}

void UXSWidgetController::BroadcastAbilityInfo()
{
	// if (!GetXSASC()->bStartupAbilitiesGiven) return;

	FForEachAbility BroadcastDelegate;
	BroadcastDelegate.BindLambda([this](const FGameplayAbilitySpec& AbilitySpec)
	{
		FXSAbilityInfo Info = AbilityInfo->FindAbilityInfoForTag(XSAbilitySystemComponent->GetAbilityTagFromSpec(AbilitySpec));
		Info.InputTag = XSAbilitySystemComponent->GetInputTagFromSpec(AbilitySpec);
		Info.StatusTag = XSAbilitySystemComponent->GetStatusFromSpec(AbilitySpec);
		UIAbilityInfoDelegate.Broadcast(Info);
	});
	GetXSASC()->ForEachAbility(BroadcastDelegate);
}

AXSPlayerController* UXSWidgetController::GetXSPC()
{
	if (XSPlayerController == nullptr)
	{
		XSPlayerController = Cast<AXSPlayerController>(PlayerController);
	}
	return XSPlayerController;
}

AXSPlayerState* UXSWidgetController::GetXSPS()
{
	if (XSPlayerState == nullptr)
	{
		XSPlayerState = Cast<AXSPlayerState>(PlayerState);
	}
	return XSPlayerState;
}

UXSAbilitySystemComponent* UXSWidgetController::GetXSASC()
{
	if (XSAbilitySystemComponent == nullptr)
	{
		XSAbilitySystemComponent = Cast<UXSAbilitySystemComponent>(AbilitySystemComponent);
	}
	return XSAbilitySystemComponent;
}

UXSAttributeSet* UXSWidgetController::GetXSAS()
{
	if (XSAttributeSet == nullptr)
	{
		XSAttributeSet = Cast<UXSAttributeSet>(AttributeSet);
	}
	return XSAttributeSet;
}
