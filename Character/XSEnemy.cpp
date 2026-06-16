// Fill out your copyright notice in the Description page of Project Settings.


#include "XSEnemy.h"

#include "XSCharacter.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "XSGASStudy/XSGameplayTags.h"
#include "XSGASStudy/XSGASFunctionLibrary.h"
#include "XSGASStudy/UI/Widget/Core/XSUserWidget.h"


// Sets default values
AXSEnemy::AXSEnemy()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	AbilitySystemComponent = CreateDefaultSubobject<UXSAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	AttributeSet = CreateDefaultSubobject<UXSAttributeSet>("AttributeSet");
	
	EnemyNameplate = CreateDefaultSubobject<UWidgetComponent>("EnemyNameplate");
	EnemyNameplate->SetupAttachment(RootComponent);
}

void AXSEnemy::HighlightActor()
{
	GetMesh()->SetOverlayMaterial(HighLightMaterial);
	
	// GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("HighlightActor"));
}

void AXSEnemy::UnHighlightActor()
{
	GetMesh()->SetOverlayMaterial(nullptr);
	
	// GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("UnHighlightActor"));
}

bool AXSEnemy::EnemyIsDead_Implementation() const
{
	return bDead;
}

void AXSEnemy::SetCombatTarget_Implementation(AActor* InCombatTarget)
{
	CombatTarget = InCombatTarget;
}

AActor* AXSEnemy::GetCombatTarget_Implementation() const
{
	return CombatTarget;
}

void AXSEnemy::BroadcastInitialValues()
{
	const UXSAttributeSet* XSAS = Cast<UXSAttributeSet>(AttributeSet);
	OnUIEnemyHealthChanged.Broadcast(XSAS->GetHealth());
	OnUIEnemyManaChanged.Broadcast(XSAS->GetMana());
	OnUIEnemyMaxHealthChanged.Broadcast(XSAS->GetMaxHealth());
	OnUIEnemyMaxManaChanged.Broadcast(XSAS->GetMaxMana());
}

void AXSEnemy::HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	bHitReacting = NewCount > 0;
	GetCharacterMovement()->MaxWalkSpeed = bHitReacting ? 0.f : BaseWalkSpeed;
	
	if (XSAIController && XSAIController->GetBlackboardComponent())
	{
		XSAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), bHitReacting);
	}
	
}

void AXSEnemy::StunTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	Super::StunTagChanged(CallbackTag, NewCount);
	
	if (XSAIController && XSAIController->GetBlackboardComponent())
	{
		XSAIController->GetBlackboardComponent()->SetValueAsBool(FName("IsStun"), bIsStunned);
	}
}

// Called when the game starts or when spawned
void AXSEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	
	XSInitAbilityActorInfo();
	
	if (HasAuthority())
	{
		UXSGASFunctionLibrary::GiveStartupAbilities(this, CharacterClass, AbilitySystemComponent);
	}
	
	const UXSAttributeSet* XSAS = Cast<UXSAttributeSet>(AttributeSet);
	
	if (UXSUserWidget* UserWidget = Cast<UXSUserWidget>(EnemyNameplate->GetUserWidgetObject()))
	{
		UserWidget->SetWidgetController(this);
	}
	
	if (XSAS)
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(XSAS->GetHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnUIEnemyHealthChanged.Broadcast(Data.NewValue);
			}
		);
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(XSAS->GetMaxHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnUIEnemyMaxHealthChanged.Broadcast(Data.NewValue);
			}
		);
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(XSAS->GetManaAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnUIEnemyManaChanged.Broadcast(Data.NewValue);
			}
		);
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(XSAS->GetMaxManaAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& Data)
			{
				OnUIEnemyMaxManaChanged.Broadcast(Data.NewValue);
			}
		);
		
		AbilitySystemComponent->RegisterGameplayTagEvent(FXSGameplayTags::Get().Effects_HitReact, EGameplayTagEventType::NewOrRemoved).AddUObject(
			this,
			&AXSEnemy::HitReactTagChanged
		);

		
	}
}

void AXSEnemy::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	if (!HasAuthority()) return;
	XSAIController = Cast<AXSAIController>(NewController);
	XSAIController->GetBlackboardComponent()->InitializeBlackboard(*BehaviorTree->BlackboardAsset);
	XSAIController->RunBehaviorTree(BehaviorTree);
	XSAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), false);
}

void AXSEnemy::XSInitAbilityActorInfo()
{
	Super::XSInitAbilityActorInfo();
	
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	// Cast<UXSAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();
	
	
	AbilitySystemComponent->RegisterGameplayTagEvent(FXSGameplayTags::Get().Debuff_Stun, EGameplayTagEventType::NewOrRemoved).AddUObject(this, &AXSEnemy::StunTagChanged);
	
	if (HasAuthority())
	{
		// 确保AttributeSet已经正确初始化后再应用默认属性效果
		EnemyInitializeDefaultAttributes();
	}
	
	// ASC 注册委托，主要用于执行角色增减标签触发对用事件
	OnAscRegistered.Broadcast(AbilitySystemComponent);
}

void AXSEnemy::EnemyInitializeDefaultAttributes()
{
	UXSGASFunctionLibrary::InitializeDefaultAttributes(this, CharacterClass, CharacterLevel, AbilitySystemComponent);
}



