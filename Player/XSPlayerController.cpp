// Fill out your copyright notice in the Description page of Project Settings.


#include "XSPlayerController.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameplayTagContainer.h"
#include "NavigationPath.h"
#include "NavigationSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "XSPlayerState.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "XSGASStudy/XSGameplayTags.h"
#include "XSGASStudy/Input/XSEnhancedInputComponent.h"
#include "XSGASStudy/Log/XSGASLog.h"
#include "XSGASStudy/UI/HUD/XSHUD.h"
#include "XSGASStudy/UI/Widget/DamageTextComponent.h"

AXSPlayerController::AXSPlayerController()
{
	bReplicates = true;
	
	// 在构造函数中创建 Spline 组件，挂到根上
	Spline = CreateDefaultSubobject<USplineComponent>(TEXT("Spline"));
}

void AXSPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	
	CursorTrace();
	
	AutoRun();
}

void AXSPlayerController::ShowDamageNumber_Implementation(float DamageAmount, ACharacter* TargetCharacter, bool bBlock, bool bCriticalHit)
{
	if (IsValid(TargetCharacter) && DamageTextComponentClass)
	{
		UDamageTextComponent* DamageText = NewObject<UDamageTextComponent>(TargetCharacter, DamageTextComponentClass);
		DamageText->RegisterComponent();
		DamageText->AttachToComponent(TargetCharacter->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
		DamageText->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		// UUserWidget* Widget = 
		DamageText->SetDamageText(DamageAmount, bBlock, bCriticalHit);
	}

}

void AXSPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	// 不能用 GetWorld()->GetSubsystemChecked<UEnhancedInputLocalPlayerSubsystem>()
	UEnhancedInputLocalPlayerSubsystem* EnhancedInputLocalPlayerSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (EnhancedInputLocalPlayerSubsystem)
	{
		EnhancedInputLocalPlayerSubsystem->AddMappingContext(XSContext, 0);
		
	}

	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;

	FInputModeGameAndUI InputModeData;
	InputModeData.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputModeData.SetHideCursorDuringCapture(false);
	SetInputMode(InputModeData);
	
	// // 服务器/本地直接初始化
	// if (IsLocalController())
	// {
	// 	AXSPlayerState* XSPlayerState = GetPlayerState<AXSPlayerState>();
	// 	if (!XSPlayerState) return;
	//
	// 	UAbilitySystemComponent* ASC = XSPlayerState->GetAbilitySystemComponent();
	// 	UAttributeSet* AS = XSPlayerState->GetAttributeSet();
 //    
	// 	AXSHUD* XSHUD = Cast<AXSHUD>(GetHUD());
	// 	if (XSHUD)
	// 	{
	// 		XSHUD->InitOverlay(this, XSPlayerState, ASC, AS);
	// 	}
	// }
}

void AXSPlayerController::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	
	// AXSPlayerState* XSPlayerState = GetPlayerState<AXSPlayerState>();
	// if (!XSPlayerState) return;
	//
	// UAbilitySystemComponent* ASC = XSPlayerState->GetAbilitySystemComponent();
	// UAttributeSet* AS = XSPlayerState->GetAttributeSet();
 //    
	// AXSHUD* XSHUD = Cast<AXSHUD>(GetHUD());
	// if (XSHUD)
	// {
	// 	XSHUD->InitOverlay(this, XSPlayerState, ASC, AS);
	// }
}

void AXSPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	UXSEnhancedInputComponent* XSEnhancedInputComponent = Cast<UXSEnhancedInputComponent>(InputComponent);
	

	if (XSEnhancedInputComponent)
	{
		XSEnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AXSPlayerController::Move);
		XSEnhancedInputComponent->BindAction(SpringArmLengthAction, ETriggerEvent::Triggered, this, &AXSPlayerController::SpringArmLengthUpdate);
		XSEnhancedInputComponent->BindAction(ShiftAction, ETriggerEvent::Triggered, this, &AXSPlayerController::ShiftPressed);
		XSEnhancedInputComponent->BindAction(ShiftAction, ETriggerEvent::Completed, this, &AXSPlayerController::ShiftReleased);
	
		XSEnhancedInputComponent->BindAbilityActions(XSInputConfig, this, &AXSPlayerController::AbilityInputTagPressed, &AXSPlayerController::AbilityInputTagReleased, &AXSPlayerController::AbilityInputTagHeld);
	}
	
}

void AXSPlayerController::Move(const FInputActionValue& InputActionValue)
{
	const FVector2D InputAxisVector = InputActionValue.Get<FVector2D>();
	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		ControlledPawn->AddMovementInput(ForwardDirection, InputAxisVector.Y);
		ControlledPawn->AddMovementInput(RightDirection, InputAxisVector.X);
	}
}

void AXSPlayerController::SpringArmLengthUpdate(const FInputActionValue& InputActionValue)
{
	// 获取鼠标滚轮的输入值（通常为1或-1）
	const float ScrollValue = InputActionValue.Get<float>();
    
	// 获取控制的弹簧臂组件
	USpringArmComponent* SpringArm = GetControlledSpringArm();
	if (SpringArm)
	{
		// 计算新的弹簧臂长度
		float CurrentLength = SpringArm->TargetArmLength;
		float NewLength = CurrentLength + (ScrollValue * SpringArmLengthStep);
        
		// 限制长度在最小和最大值之间
		NewLength = FMath::Clamp(NewLength, SpringArmLengthMin, SpringArmLengthMax);
        
		// 应用新的长度
		SpringArm->TargetArmLength = NewLength;
    	
		UE_LOG(LogXSGAS, Warning, TEXT("Spring Arm Length: %.1f"), NewLength);
	}
}

void AXSPlayerController::CursorTrace()
{
	// 用于玩家有该标签则取消高亮
	if (GetASC() && GetASC()->HasMatchingGameplayTag(FXSGameplayTags::Get().Player_Block_CursorTrace))
	{
		if (LastActor) LastActor->UnHighlightActor();
		if (ThisActor) ThisActor->UnHighlightActor();
		LastActor = nullptr;
		ThisActor = nullptr;
		return;
	}
	
	GetHitResultUnderCursor(ECC_Visibility, false, CursorHit);
	if (!CursorHit.bBlockingHit) return;
	
	LastActor = ThisActor;
	ThisActor = CursorHit.GetActor();

	if (LastActor != ThisActor)
	{
		if (LastActor) LastActor->UnHighlightActor();
		if (ThisActor) ThisActor->HighlightActor();
	}
}

UXSAbilitySystemComponent* AXSPlayerController::GetASC()
{
	XSASC = Cast<UXSAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn<APawn>()));
	return XSASC;
}




void AXSPlayerController::BuildSplinePath(const FVector& Destination)
{
	APawn* ControlledPawn = GetPawn<APawn>();
	if (!ControlledPawn) return;

	// 用 UNavigationSystemV1 查询导航路径
	UNavigationPath* NavPath = UNavigationSystemV1::FindPathToLocationSynchronously(this,ControlledPawn->GetActorLocation(),Destination);

	if (!NavPath || NavPath->PathPoints.Num() == 0) return;

	// 将路径点写入 Spline
	Spline->ClearSplinePoints();
	for (const FVector& Point : NavPath->PathPoints)
	{
		Spline->AddSplinePoint(Point, ESplineCoordinateSpace::World);
	}
	CachedDestination = NavPath->PathPoints.Last();
	bAutoRunning = true;
}

void AXSPlayerController::AutoRun()
{
	if (!bAutoRunning) return;

	APawn* ControlledPawn = GetPawn<APawn>();
	if (!ControlledPawn) return;

	// 找到 Spline 上距离 Pawn 最近的点
	const FVector LocationOnSpline = Spline->FindLocationClosestToWorldLocation(ControlledPawn->GetActorLocation(), ESplineCoordinateSpace::World);

	// 取该点切线方向作为移动方向
	const FVector Direction = Spline->FindDirectionClosestToWorldLocation(ControlledPawn->GetActorLocation(), ESplineCoordinateSpace::World);

	ControlledPawn->AddMovementInput(Direction);

	// 到达终点则停止
	const float DistanceToDestination = (LocationOnSpline - CachedDestination).Length();
	if (DistanceToDestination <= AutoRunAcceptanceRadius)
	{
		bAutoRunning = false;
	}
}


void AXSPlayerController::AbilityInputTagPressed(FGameplayTag InputTag)
{
	const FXSGameplayTags& XSGameplayTags = FXSGameplayTags::Get();
	
	// 用于玩家有该标签则取消按下
	if (GetASC() && GetASC()->HasMatchingGameplayTag(FXSGameplayTags::Get().Player_Block_InputPressed))
	{
		return;
	}
	
	// 移动 Tag：记录按下时的状态
	if (InputTag.MatchesTagExact(XSGameplayTags.InputTag_LMB))
	{
		FollowTime = 0.f;
		bTargeting = (ThisActor != nullptr); // 当前是否悬停在敌人上
		if (bTargeting || bShiftKeyDown)
		{
			if (GetASC()) GetASC()->AbilityInputTagPressed(InputTag);
		}
		bAutoRunning = false;
		return;
	}
	
	GetASC()->AbilityInputTagPressed(InputTag);
}

void AXSPlayerController::AbilityInputTagReleased(FGameplayTag InputTag)
{
	const FXSGameplayTags& XSGameplayTags = FXSGameplayTags::Get();
	
	// 用于玩家有该标签则取消松开
	if (GetASC() && GetASC()->HasMatchingGameplayTag(FXSGameplayTags::Get().Player_Block_InputReleased))
	{
		return;
	}
	
	if (GetASC()) GetASC()->AbilityInputTagReleased(InputTag);
	
	// 移动 Tag：短按则寻路，长按松开则停止（长按已在 Held 里实时移动，松手自然停）
	if (InputTag.MatchesTagExact(XSGameplayTags.InputTag_LMB))
	{
		if (!bTargeting && FollowTime <= ShortPressThreshold)
		{
			// 短按：用导航系统生成路径，启动 AutoRun
			BuildSplinePath(CachedDestination);
		}
		FollowTime = 0.f;
		
		if (GetASC() && GetASC()->HasMatchingGameplayTag(FXSGameplayTags::Get().Player_Block_ClickNiagaraSystem))
		{
			return;
		}
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, ClickNiagaraSystem, CachedDestination);
		
	}
}

void AXSPlayerController::AbilityInputTagHeld(FGameplayTag InputTag)
{
	const FXSGameplayTags& XSGameplayTags = FXSGameplayTags::Get();
	
	// 用于玩家有该标签则取消长按
	if (GetASC() && GetASC()->HasMatchingGameplayTag(FXSGameplayTags::Get().Player_Block_InputHeld))
	{
		return;
	}
	
	if (GetASC()) GetASC()->AbilityInputTagHeld(InputTag);
	
	// 移动 Tag：长按跟随鼠标
	if (InputTag.MatchesTagExact(XSGameplayTags.InputTag_LMB))
	{
		// 悬停敌人时交给 GAS 处理技能，不移动
		if (bTargeting) return;

		FollowTime += GetWorld()->GetDeltaSeconds();

		// 持续更新目标位置为当前鼠标命中点
		if (CursorHit.bBlockingHit)
		{
			CachedDestination = CursorHit.ImpactPoint;
		}

		// 直接推动 Pawn 朝鼠标方向移动
		if (APawn* ControlledPawn = GetPawn<APawn>())
		{
			const FVector Direction = (CachedDestination - ControlledPawn->GetActorLocation()).GetSafeNormal();
			ControlledPawn->AddMovementInput(Direction);
		}
	}
}



USpringArmComponent* AXSPlayerController::GetControlledSpringArm() const
{
	// 获取控制的Pawn
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn)
	{
		return nullptr;
	}
    
	// 尝试查找弹簧臂组件
	TArray<USpringArmComponent*> SpringArmComponents;
	ControlledPawn->GetComponents(SpringArmComponents);
    
	// 返回找到的第一个弹簧臂组件
	if (SpringArmComponents.Num() > 0)
	{
		return SpringArmComponents[0];
	}
    
	return nullptr;
}
