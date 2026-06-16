// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/AssetManager.h"
#include "XSAssetManager.generated.h"

/**
 * 
 */
UCLASS()
class XSGASSTUDY_API UXSAssetManager : public UAssetManager
{
	GENERATED_BODY()
	
public:

	static UXSAssetManager& Get();

protected:

	virtual void StartInitialLoading() override;
};
