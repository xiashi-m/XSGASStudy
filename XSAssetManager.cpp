// Fill out your copyright notice in the Description page of Project Settings.


#include "XSAssetManager.h"

#include "XSGameplayTags.h"

UXSAssetManager& UXSAssetManager::Get()
{
	check(GEngine);
	
	UXSAssetManager* AuraAssetManager = Cast<UXSAssetManager>(GEngine->AssetManager);
	return *AuraAssetManager;
}

void UXSAssetManager::StartInitialLoading()
{
	Super::StartInitialLoading();
	
	FXSGameplayTags::InitializeNativeGameplayTags();
}
