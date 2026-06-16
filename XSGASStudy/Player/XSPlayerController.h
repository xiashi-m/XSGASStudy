// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "NiagaraSystem.h"
#include "Components/SplineComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "XSGASStudy/ASC/Core/XSAbilitySystemComponent.h"
#include "XSGASStudy/Input/XSInputConfig.h"
#include "XSGASStudy/Interface/EnemyInterface.h"
#include "XSGASStudy/UI/Widget/DamageTextComponent.h"
#include "XSPlayerController.generated.h"

struct FGameplayTag;
/**
 * 
 */
UCLASS()
class XSGASSTUDY_API AXSPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AXSPlayerController();
	virtual void PlayerTick(float DeltaTime) override;
	
	UFUNCTION(Client, Reliable)
	void ShowDamageNumber(float DamageAmount, ACharacter* TargetCharacter, bool bBlock, bool bCriticalHit);
protected:
	virtual void BeginPlay() override;
	
	virtual void OnRep_PlayerState() override; 
	
	virtual void SetupInputComponent() override;
private:
	UPROPERTY(EditAnywhere, Category="XS|Input")
	TObjectPtr<UInputMappingContext> XSContext;

	UPROPERTY(EditAnywhere, Category="XS|Input")
	TObjectPtr<UInputAction> MoveAction;
		
	UPROPERTY(EditAnywhere, Category="XS|Input")
	TObjectPtr<UInputAction> ShiftAction;
		
	UPROPERTY(EditAnywhere, Category="XS|Input")
	TObjectPtr<UInputAction> SpringArmLengthAction;
	
	/** 弹簧臂长度控制参数 */
	UPROPERTY(EditAnywhere, Category = "XS|Camera")
	float SpringArmLengthMin = 300.0f;

	UPROPERTY(EditAnywhere, Category = "XS|Camera")
	float SpringArmLengthMax = 2500.0f;

	UPROPERTY(EditAnywhere, Category = "XS|Camera")
	float SpringArmLengthStep = 50.0f;
	
	USpringArmComponent* GetControlledSpringArm() const;

	void Move(const FInputActionValue& InputActionValue);
	void SpringArmLengthUpdate(const FInputActionValue& InputActionValue);
	
	FHitResult CursorHit;
	void CursorTrace();
	TScriptInterface<IEnemyInterface> LastActor;
	TScriptInterface<IEnemyInterface> ThisActor;
	
	UPROPERTY()
	TObjectPtr<UXSAbilitySystemComponent> XSASC;
	
	UXSAbilitySystemComponent* GetASC();

	void BuildSplinePath(const FVector& Destination);
	
	void ShiftPressed() { bShiftKeyDown = true; };
	void ShiftReleased() { bShiftKeyDown = false; };
	bool bShiftKeyDown = false;

	void AbilityInputTagPressed(FGameplayTag InputTag);
	void AbilityInputTagReleased(FGameplayTag InputTag);
	void AbilityInputTagHeld(FGameplayTag InputTag);
	
	UPROPERTY(EditDefaultsOnly, Category = "XS|Input")
	TObjectPtr<UXSInputConfig> XSInputConfig;
	
	FVector CachedDestination = FVector::ZeroVector;
	float FollowTime = 0.f;
	float ShortPressThreshold = 0.5f;
	bool bAutoRunning = false;
	bool bTargeting = false;
	
	UPROPERTY(EditDefaultsOnly)
	float AutoRunAcceptanceRadius = 50.f;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USplineComponent> Spline;

	void AutoRun();
	
	// 伤害文本
	UPROPERTY(EditDefaultsOnly, Category="XS|Widget")
	TSubclassOf<UDamageTextComponent> DamageTextComponentClass;
	
	UPROPERTY(EditDefaultsOnly, Category="XS|ClickNiagaraSystem")
	TObjectPtr<UNiagaraSystem> ClickNiagaraSystem;
	

};
