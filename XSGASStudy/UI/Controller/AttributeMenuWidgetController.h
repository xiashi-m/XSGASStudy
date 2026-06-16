// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Core/XSWidgetController.h"
#include "XSGASStudy/ASC/Data/XSAttributesInfo.h"
#include "AttributeMenuWidgetController.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAttributeInfoSignature, const FXSAttributeInfo&, AttributeInfo);

UCLASS(Blueprintable)
class XSGASSTUDY_API UAttributeMenuWidgetController : public UXSWidgetController
{
	GENERATED_BODY()
	
public:
	UAttributeMenuWidgetController();
	
	virtual void BroadcastInitialValues() override;
	virtual void BindCallbacksToDependencies() override;
	
	UFUNCTION(BlueprintCallable)
	void UpgradeAttribute(const FGameplayTag& AttributeTag);
	
	UPROPERTY(BlueprintAssignable, Category="XS|Attributes")
	FOnPlayerStatChangedSignature OnUIAttributePointsChangedDelegate;
	
	UPROPERTY(BlueprintAssignable, Category="XS|WidgetController")
	FAttributeInfoSignature OnUIAttributeInfoChangedDelegate;
	

	
protected:
	UPROPERTY(EditDefaultsOnly, Category="XS|WidgetController")
	TObjectPtr<UXSAttributesInfo> AttributeInfo;
	
private:
	void BroadcastAttributeInfo(const FGameplayTag& AttributeTag, const FGameplayAttribute& Attribute);
};
