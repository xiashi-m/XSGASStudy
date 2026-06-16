// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Components/WidgetComponent.h"
#include "Core/XSCharacterBase.h"
#include "XSGASStudy/AI/XSAIController.h"
#include "XSGASStudy/Interface/EnemyInterface.h"
#include "XSEnemy.generated.h"

UCLASS()
class XSGASSTUDY_API AXSEnemy : public AXSCharacterBase, public IEnemyInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AXSEnemy();
	
	/** Enemy Interface */
	void HighlightActor() override;
	void UnHighlightActor() override;
	virtual bool EnemyIsDead_Implementation() const override;
	virtual void SetCombatTarget_Implementation(AActor* InCombatTarget) override;
	virtual AActor* GetCombatTarget_Implementation() const override;
	/** end Enemy Interface */
	
	UFUNCTION(BlueprintCallable, Category = "XS|Enemy")
	void BroadcastInitialValues();
	
	void HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount);
	
	UPROPERTY(BlueprintReadOnly, Category = "XS|Combat")
	bool bHitReacting = false;
	
	
	UPROPERTY(BlueprintReadWrite, Category = "XS|Combat")
	TObjectPtr<AActor> CombatTarget;
	
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void PossessedBy(AController* NewController) override;
	
	virtual void StunTagChanged(const FGameplayTag CallbackTag, int32 NewCount) override;
	
	UPROPERTY(BlueprintAssignable)
	FOnCharacterAttributeChangedSignature OnUIEnemyHealthChanged;

	UPROPERTY(BlueprintAssignable)
	FOnCharacterAttributeChangedSignature OnUIEnemyMaxHealthChanged;
	
	UPROPERTY(BlueprintAssignable)
	FOnCharacterAttributeChangedSignature OnUIEnemyManaChanged;
	
	UPROPERTY(BlueprintAssignable)
	FOnCharacterAttributeChangedSignature OnUIEnemyMaxManaChanged;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> EnemyNameplate;

	virtual void XSInitAbilityActorInfo() override;
	void EnemyInitializeDefaultAttributes();
private:
	/** 高亮材质 */
	UPROPERTY(EditAnywhere, Category =  "XS|Material")
	TObjectPtr<UMaterialInterface> HighLightMaterial;
	
	UPROPERTY(EditAnywhere, Category = "XS|AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;

	UPROPERTY()
	TObjectPtr<AXSAIController> XSAIController;
};
