// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "XSAIController.generated.h"

UCLASS()
class XSGASSTUDY_API AXSAIController : public AAIController
{
	GENERATED_BODY()

public:

	// Sets default values for this actor's properties
	AXSAIController();

	UPROPERTY()
	TObjectPtr<UBehaviorTreeComponent> BehaviorTreeComponent;
};
