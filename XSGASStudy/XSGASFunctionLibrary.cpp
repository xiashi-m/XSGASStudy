// Fill out your copyright notice in the Description page of Project Settings.


#include "XSGASFunctionLibrary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "ASC/Data/XSCharacterClassInfo.h"
#include "Engine/OverlapResult.h"
#include "Game/XSGameModeBase.h"
#include "Interface/CombatInterface.h"
#include "Interface/PlayerInterface.h"
#include "Kismet/GameplayStatics.h"
#include "Types/XSGASTypes.h"
#include "UI/HUD/XSHUD.h"

bool UXSGASFunctionLibrary::MakeWidgetControllerParameter(const UObject* WorldContext, FWidgetControllerParams& Parameter, AXSHUD*& HUD)
{
	if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(WorldContext, 0))
	{
		HUD = Cast<AXSHUD>(PlayerController->GetHUD());
		if (HUD)
		{
			AXSPlayerState* PlayerState = PlayerController->GetPlayerState<AXSPlayerState>();
			UAbilitySystemComponent* ASC = PlayerState->GetAbilitySystemComponent();
			UAttributeSet* AttributeSet = PlayerState->GetAttributeSet();
			
			Parameter.PlayerController = PlayerController;
			Parameter.AttributeSet = AttributeSet;
			Parameter.AbilitySystemComponent = ASC;
			Parameter.PlayerState = PlayerState;
			return true;
		}	
	}
	return false;
}

UOverlayWidgetController* UXSGASFunctionLibrary::GetXSOverLayWidgetController(const UObject* WorldContext)
{
	FWidgetControllerParams Parameter;
	AXSHUD* HUD = nullptr;
	if (MakeWidgetControllerParameter(WorldContext, Parameter, HUD))
	{
		return HUD->GetOverlayWidgetController(Parameter);
	}
	return nullptr;
}

UAttributeMenuWidgetController* UXSGASFunctionLibrary::GetXSAttributeMenuWidgetController(const UObject* WorldContext)
{
	FWidgetControllerParams Parameter;
	AXSHUD* HUD = nullptr;
	if (MakeWidgetControllerParameter(WorldContext, Parameter, HUD))
	{
		UAttributeMenuWidgetController* WidgetController = HUD->GetXSAttributeMenuWidgetController(Parameter);
		return WidgetController;
	}
	return nullptr;
}

USkillMenuWidgetController* UXSGASFunctionLibrary::GetSkillMenuWidgetController(const UObject* WorldContextObject)
{
	FWidgetControllerParams WCParams;
	AXSHUD* HUD = nullptr;
	if (MakeWidgetControllerParameter(WorldContextObject, WCParams, HUD))
	{
		return HUD->GetSkillMenuWidgetController(WCParams);
	}
	return nullptr;
}

void UXSGASFunctionLibrary::InitializeDefaultAttributes(const UObject* WorldContextObject, ECharacterClass CharacterClass, float Level, UAbilitySystemComponent* ASC)
{
	AXSGameModeBase* XSGameMode = Cast<AXSGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (XSGameMode == nullptr) return;

	AActor* AvatarActor = ASC->GetAvatarActor();
	UXSCharacterClassInfo* CharacterClassInfo = XSGameMode->CharacterClassInfo;
	FCharacterClassDefaultInfo ClassDefaultInfo = CharacterClassInfo->GetClassDefaultInfo(CharacterClass);

	if (ClassDefaultInfo.PrimaryAttributes)
	{
		FGameplayEffectContextHandle PrimaryAttributesContextHandle = ASC->MakeEffectContext();
		PrimaryAttributesContextHandle.AddSourceObject(AvatarActor);
		const FGameplayEffectSpecHandle PrimaryAttributesSpecHandle = ASC->MakeOutgoingSpec(ClassDefaultInfo.PrimaryAttributes, Level, PrimaryAttributesContextHandle);
		ASC->ApplyGameplayEffectSpecToSelf(*PrimaryAttributesSpecHandle.Data.Get());
	}

	if (ClassDefaultInfo.SecondaryAttributes)
	{
		FGameplayEffectContextHandle SecondaryAttributesContextHandle = ASC->MakeEffectContext();
		SecondaryAttributesContextHandle.AddSourceObject(AvatarActor);
		const FGameplayEffectSpecHandle SecondaryAttributesSpecHandle = ASC->MakeOutgoingSpec(ClassDefaultInfo.SecondaryAttributes, Level, SecondaryAttributesContextHandle);
		ASC->ApplyGameplayEffectSpecToSelf(*SecondaryAttributesSpecHandle.Data.Get());
	}

	if (ClassDefaultInfo.VitalAttributes)
	{
		FGameplayEffectContextHandle VitalAttributesContextHandle = ASC->MakeEffectContext();
		VitalAttributesContextHandle.AddSourceObject(AvatarActor);
		const FGameplayEffectSpecHandle VitalAttributesSpecHandle = ASC->MakeOutgoingSpec(ClassDefaultInfo.VitalAttributes, Level, VitalAttributesContextHandle);
		ASC->ApplyGameplayEffectSpecToSelf(*VitalAttributesSpecHandle.Data.Get());
	}
	
}

void UXSGASFunctionLibrary::GiveStartupAbilities(const UObject* WorldContextObject, ECharacterClass CharacterClass, UAbilitySystemComponent* ASC)
{
	AXSGameModeBase* XSGameMode = Cast<AXSGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (XSGameMode == nullptr) return;
	
	UXSCharacterClassInfo* CharacterClassInfo = XSGameMode->CharacterClassInfo;
	FCharacterClassDefaultInfo ClassDefaultInfo = CharacterClassInfo->GetClassDefaultInfo(CharacterClass);
	

	if (ASC->GetAvatarActor()->Implements<UCombatInterface>())
	{
		for (TSubclassOf<UGameplayAbility> AbilityClass : ClassDefaultInfo.StartupAbilities)
		{
			FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass, ICombatInterface::Execute_GetLevel(ASC->GetAvatarActor()));
			ASC->GiveAbility(AbilitySpec);
		}
	}
	
}

UXSCharacterClassInfo* UXSGASFunctionLibrary::GetCharacterClassInfo(const UObject* WorldContextObject)
{
	AXSGameModeBase* XSGameMode = Cast<AXSGameModeBase>(UGameplayStatics::GetGameMode(WorldContextObject));
	if (XSGameMode == nullptr)
	{
		AXSPlayerState* PlayerState = CastChecked<AXSPlayerState>(UGameplayStatics::GetPlayerState(WorldContextObject, 0));
		if (PlayerState)
		{
			return PlayerState->CharacterClassInfo;
		}
		return nullptr;
	}
	return XSGameMode->CharacterClassInfo;
}

bool UXSGASFunctionLibrary::IsBlockedHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FXSGameplayEffectContext* XSEffectContext = static_cast<const FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return XSEffectContext->IsBlockedHit();
	}
	return false;
}

bool UXSGASFunctionLibrary::IsCriticalHit(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FXSGameplayEffectContext* XSEffectContext = static_cast<const FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return XSEffectContext->IsCriticalHit();
	}
	return false;
}

bool UXSGASFunctionLibrary::IsSuccessfulDebuff(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FXSGameplayEffectContext* XSEffectContext = static_cast<const FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return XSEffectContext->IsSuccessfulDebuff();
	}
	return false;
}

float UXSGASFunctionLibrary::GetDebuffDamage(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FXSGameplayEffectContext* XSEffectContext = static_cast<const FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return XSEffectContext->GetDebuffDamage();
	}
	return 0.f;
}

float UXSGASFunctionLibrary::GetDebuffDuration(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FXSGameplayEffectContext* XSEffectContext = static_cast<const FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return XSEffectContext->GetDebuffDuration();
	}
	return 0.f;
}

float UXSGASFunctionLibrary::GetDebuffFrequency(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FXSGameplayEffectContext* XSEffectContext = static_cast<const FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		return XSEffectContext->GetDebuffFrequency();
	}
	return 0.f;
}

FGameplayTag UXSGASFunctionLibrary::GetDamageType(const FGameplayEffectContextHandle& EffectContextHandle)
{
	if (const FXSGameplayEffectContext* XSEffectContext = static_cast<const FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		if (XSEffectContext->GetDamageType().IsValid())
		{
			return *XSEffectContext->GetDamageType();
		}
	}
	return FGameplayTag();
}

void UXSGASFunctionLibrary::SetIsBlockedHit(FGameplayEffectContextHandle& EffectContextHandle, bool bInIsBlockedHit)
{
	if (FXSGameplayEffectContext* XSEffectContext = static_cast<FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		XSEffectContext->SetIsBlockedHit(bInIsBlockedHit);
	}
}

void UXSGASFunctionLibrary::SetIsCriticalHit(FGameplayEffectContextHandle& EffectContextHandle,
	bool bInIsCriticalHit)
{
	if (FXSGameplayEffectContext* XSEffectContext = static_cast<FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		XSEffectContext->SetIsCriticalHit(bInIsCriticalHit);
	}
}
void UXSGASFunctionLibrary::SetIsSuccessfulDebuff(FGameplayEffectContextHandle& EffectContextHandle,
	bool bInSuccessfulDebuff)
{
	if (FXSGameplayEffectContext* XSEffectContext = static_cast<FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		XSEffectContext->SetIsSuccessfulDebuff(bInSuccessfulDebuff);
	}
}

void UXSGASFunctionLibrary::SetDebuffDamage(FGameplayEffectContextHandle& EffectContextHandle, float InDamage)
{
	if (FXSGameplayEffectContext* XSEffectContext = static_cast<FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		XSEffectContext->SetDebuffDamage(InDamage);
	}
}

void UXSGASFunctionLibrary::SetDebuffDuration(FGameplayEffectContextHandle& EffectContextHandle, float InDuration)
{
	if (FXSGameplayEffectContext* XSEffectContext = static_cast<FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		XSEffectContext->SetDebuffDuration(InDuration);
	}
}

void UXSGASFunctionLibrary::SetDebuffFrequency(FGameplayEffectContextHandle& EffectContextHandle, float InFrequency)
{
	if (FXSGameplayEffectContext* XSEffectContext = static_cast<FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		XSEffectContext->SetDebuffFrequency(InFrequency);
	}
}

void UXSGASFunctionLibrary::SetDamageType(FGameplayEffectContextHandle& EffectContextHandle,
	const FGameplayTag& InDamageType)
{
	if (FXSGameplayEffectContext* XSEffectContext = static_cast<FXSGameplayEffectContext*>(EffectContextHandle.Get()))
	{
		const TSharedPtr<FGameplayTag> DamageType = MakeShared<FGameplayTag>(InDamageType);
		XSEffectContext->SetDamageType(DamageType);
	}
}

void UXSGASFunctionLibrary::GetLivePlayersWithinRadius(const UObject* WorldContextObject, TArray<AActor*>& OutOverlappingActors, const TArray<AActor*>& ActorsToIgnore, float Radius,
													   const FVector& SphereOrigin)
{
	FCollisionQueryParams SphereParams;
	SphereParams.AddIgnoredActors(ActorsToIgnore);
	
	if (const UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		TArray<FOverlapResult> Overlaps;
		World->OverlapMultiByObjectType(Overlaps, SphereOrigin, FQuat::Identity,
			FCollisionObjectQueryParams(FCollisionObjectQueryParams::InitType::AllDynamicObjects), FCollisionShape::MakeSphere(Radius), SphereParams);
		for (FOverlapResult& Overlap : Overlaps)
		{
			if (Overlap.GetActor()->Implements<UPlayerInterface>() && !IPlayerInterface::Execute_PlayerIsDead(Overlap.GetActor()))
			{
				ICombatInterface* CombatInterface = Cast<ICombatInterface>(Overlap.GetActor());
				if (CombatInterface)
				{
					OutOverlappingActors.AddUnique(ICombatInterface::Execute_GetAvatar(Overlap.GetActor()));
				}
				
			}
		}
	}
}

void UXSGASFunctionLibrary::GetLiveEnemiesWithinRadius(const UObject* WorldContextObject, TArray<AActor*>& OutOverlappingActors, const TArray<AActor*>& ActorsToIgnore, float Radius,
													   const FVector& SphereOrigin)
{
	FCollisionQueryParams SphereParams;
	SphereParams.AddIgnoredActors(ActorsToIgnore);
	
	if (const UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		TArray<FOverlapResult> Overlaps;
		World->OverlapMultiByObjectType(Overlaps, SphereOrigin, FQuat::Identity,
			FCollisionObjectQueryParams(FCollisionObjectQueryParams::InitType::AllDynamicObjects), FCollisionShape::MakeSphere(Radius), SphereParams);
		for (FOverlapResult& Overlap : Overlaps)
		{
			if (Overlap.GetActor()->Implements<UEnemyInterface>() && !IEnemyInterface::Execute_EnemyIsDead(Overlap.GetActor()))
			{
				ICombatInterface* CombatInterface = Cast<ICombatInterface>(Overlap.GetActor());
				if (CombatInterface)
				{
					OutOverlappingActors.AddUnique(ICombatInterface::Execute_GetAvatar(Overlap.GetActor()));
				}
				
			}
		}
	}
}

int32 UXSGASFunctionLibrary::GetXPRewardForClassAndLevel(const UObject* WorldContextObject, ECharacterClass CharacterClass, int32 CharacterLevel)
{
	UXSCharacterClassInfo* CharacterClassInfo = GetCharacterClassInfo(WorldContextObject);
	if (CharacterClassInfo == nullptr) return 0;

	const FCharacterClassDefaultInfo& Info = CharacterClassInfo->GetClassDefaultInfo(CharacterClass);
	const float XPReward = Info.XPReward.GetValueAtLevel(CharacterLevel);

	return static_cast<int32>(XPReward);
}

int32 UXSGASFunctionLibrary::GetAbilityLevel(const UObject* WorldContextObject, const TSubclassOf<UGameplayAbility> AbilityClass, const UAbilitySystemComponent* ASC)
{
	if (!ASC) return 0;

	FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromClass(AbilityClass);

	if (Spec)
	{
		return Spec->Level;
	}
	return 0;
}

UAbilityInfo* UXSGASFunctionLibrary::GetAbilityInfo(const UObject* WorldContextObject)
{
	AXSPlayerState* PlayerState = CastChecked<AXSPlayerState>(UGameplayStatics::GetPlayerState(WorldContextObject, 0));
	if (PlayerState == nullptr) return nullptr;
	return PlayerState->AbilityInfo;
}

FGameplayEffectContextHandle UXSGASFunctionLibrary::ApplyDamageEffect(const FDamageEffectParams& DamageEffectParams)
{
	const FXSGameplayTags& GameplayTags = FXSGameplayTags::Get();
	const AActor* SourceAvatarActor = DamageEffectParams.SourceAbilitySystemComponent->GetAvatarActor();
	
	FGameplayEffectContextHandle EffectContexthandle = DamageEffectParams.SourceAbilitySystemComponent->MakeEffectContext();
	EffectContexthandle.AddSourceObject(SourceAvatarActor);
	
	const FGameplayEffectSpecHandle SpecHandle = DamageEffectParams.SourceAbilitySystemComponent->MakeOutgoingSpec(DamageEffectParams.DamageGameplayEffectClass, DamageEffectParams.AbilityLevel, EffectContexthandle);

	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, DamageEffectParams.DamageType, DamageEffectParams.BaseDamage);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Chance, DamageEffectParams.DebuffChance);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Damage, DamageEffectParams.DebuffDamage);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Duration, DamageEffectParams.DebuffDuration);
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle, GameplayTags.Debuff_Frequency, DamageEffectParams.DebuffFrequency);
	
	DamageEffectParams.TargetAbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data);
	return EffectContexthandle;
}

TArray<FRotator> UXSGASFunctionLibrary::EvenlySpacedRotators(const FVector& Forward, const FVector& Axis, float Spread, int32 NumRotators)
{
	TArray<FRotator> Rotators;
	
	const FVector LeftOfSpread = Forward.RotateAngleAxis(-Spread / 2.f, Axis);
	if (NumRotators > 1)
	{
		const float DeltaSpread = Spread / (NumRotators - 1);
		for (int32 i = 0; i < NumRotators; i++)
		{
			const FVector Direction = LeftOfSpread.RotateAngleAxis(DeltaSpread * i, FVector::UpVector);
			Rotators.Add(Direction.Rotation());
		}
	}
	else
	{
		Rotators.Add(Forward.Rotation());
	}
	return Rotators;
}

void UXSGASFunctionLibrary::GetClosestTargets(int32 MaxTargets, const TArray<AActor*>& Actors, TArray<AActor*>& OutClosestTargets, const FVector& Origin)
{
	OutClosestTargets.Reset();
	
	if (MaxTargets <= 0 || Actors.Num() == 0)
	{
		return;
	}

	if (Actors.Num() <= MaxTargets)
	{
		OutClosestTargets = Actors;
		return;
	}

	struct FActorDistance
	{
		AActor* Actor;
		double DistanceSquared;
	};

	TArray<FActorDistance> Distances;
	Distances.Reserve(Actors.Num());

	for (AActor* Actor : Actors)
	{
		if (Actor)
		{
			const double DistanceSquared = (Actor->GetActorLocation() - Origin).SizeSquared();
			Distances.Emplace(FActorDistance{ Actor, DistanceSquared });
		}
	}

	Distances.Sort([](const FActorDistance& A, const FActorDistance& B)
	{
		return A.DistanceSquared < B.DistanceSquared;
	});

	const int32 NumToAdd = FMath::Min(MaxTargets, Distances.Num());
	OutClosestTargets.Reserve(NumToAdd);
	
	for (int32 i = 0; i < NumToAdd; ++i)
	{
		OutClosestTargets.Add(Distances[i].Actor);
	}
}
