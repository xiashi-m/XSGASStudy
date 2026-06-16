// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "XSGASStudy/ASC/Data/XSCharacterClassInfo.h"
#include "XSGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class XSGASSTUDY_API AXSGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, Category = "XSGAS|Character Class Defaults")
	TObjectPtr<UXSCharacterClassInfo> CharacterClassInfo;
};
