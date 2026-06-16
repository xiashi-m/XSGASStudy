// Fill out your copyright notice in the Description page of Project Settings.


#include "AttributeMenuWidgetController.h"

UAttributeMenuWidgetController::UAttributeMenuWidgetController()
{
}

void UAttributeMenuWidgetController::BroadcastInitialValues()
{
	Super::BroadcastInitialValues();
	
	check(GetXSAS());
	
	
	for (auto Element : AttributeInfo->AttributeInfos)
	{
		BroadcastAttributeInfo(Element.AttributeTag, Element.Attribute);
	}
	
	
	OnUIAttributePointsChangedDelegate.Broadcast(GetXSAS()->GetAttributePoints());
}

void UAttributeMenuWidgetController::BindCallbacksToDependencies()
{
	Super::BindCallbacksToDependencies();
	
	check(GetXSAS());


	for (auto Element : AttributeInfo->AttributeInfos)
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Element.Attribute).AddLambda(
			[this, Element](const FOnAttributeChangeData& Data)
			{
				BroadcastAttributeInfo(Element.AttributeTag, Element.Attribute);
			}
		);
		
	}
	
	AXSPlayerState* XSPS = CastChecked<AXSPlayerState>(PlayerState);
	XSPS->OnAttributePointsChangedDelegate.AddLambda(
		[this](int32 Points)
		{
			OnUIAttributePointsChangedDelegate.Broadcast(Points);
		}
	);
}

void UAttributeMenuWidgetController::UpgradeAttribute(const FGameplayTag& AttributeTag)
{
	check(GetXSASC());
	GetXSASC()->UpgradeAttribute(AttributeTag);
}

void UAttributeMenuWidgetController::BroadcastAttributeInfo(const FGameplayTag& AttributeTag, const FGameplayAttribute& Attribute)
{
	FXSAttributeInfo Info = AttributeInfo->FindAttributeInfoByTag(AttributeTag);
	Info.AttributeValue = Attribute.GetNumericValue(AttributeSet);
	
	OnUIAttributeInfoChangedDelegate.Broadcast(Info);
}
