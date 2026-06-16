// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "XSGASStudy/ASC/Core/XSAttributeSet.h"
#include "XSGASStudy/ASC/Data/XSCharacterClassInfo.h"
#include "XSGASStudy/ASC/Debuff/DebuffNiagaraComponent.h"
#include "XSGASStudy/Interface/CombatInterface.h"
#include "XSCharacterBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCharacterAttributeChangedSignature, float, NewValue);

UCLASS()
class XSGASSTUDY_API AXSCharacterBase : public ACharacter, public IAbilitySystemInterface, public ICombatInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AXSCharacterBase();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	UAttributeSet* GetAttributeSet() const { return AttributeSet; }
	
	/** Combat Interface */
	virtual int32 GetLevel_Implementation() override;
	virtual FVector GetCombatSocketLocation_Implementation(const FGameplayTag& MontageTag) override;
	virtual void Die() override;
	virtual UAnimMontage* GetHitReactMontage_Implementation() override;	
	virtual TArray<FTaggedMontage> GetAttackMontages_Implementation() override;
	virtual AActor* GetAvatar_Implementation() override;
	virtual ECharacterClass GetCharacterClass_Implementation() override;
	virtual bool IsDead_Implementation() const override;
	virtual FOnASCRegistered GetOnASCRegisteredDelegate() override;
	virtual FOnDeathSignature& GetOnDeathDelegate() override;
	virtual UStaticMeshComponent* GetWeapon_Implementation() override;
	virtual void SetIsBeingShocked_Implementation(bool bInShock) override;
	virtual bool IsBeingShocked_Implementation() const override;
	/** end Combat Interface */
	
	FOnASCRegistered OnAscRegistered;
	FOnDeathSignature OnDeath;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "XS|Character Class Defaults")
	int32 CharacterLevel = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "XS|Character Class Defaults")
	ECharacterClass CharacterClass = ECharacterClass::Player;
	
	UPROPERTY(EditAnywhere, Category = "XS|Combat")
	TArray<FTaggedMontage> AttackMontages;
	
	UPROPERTY(Replicated, BlueprintReadOnly)
	bool bIsBeingShocked = false;
	
	UPROPERTY(ReplicatedUsing=OnRep_Stunned, BlueprintReadOnly)
	bool bIsStunned = false;
	
	UFUNCTION()
	virtual void OnRep_Stunned();
	
	virtual void StunTagChanged(const FGameplayTag CallbackTag, int32 NewCount);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual void XSInitAbilityActorInfo();
	
	
	UPROPERTY(EditAnywhere, Category = "XS|Combat")
	TObjectPtr<UStaticMeshComponent> Weapon;
	
	UPROPERTY(EditAnywhere, Category = "XS|Combat")
	FName WeaponSocketName;
	
	UPROPERTY(EditAnywhere, Category = "XS|Combat")
	FName WeaponLaunchSocketName;
	
	UPROPERTY(EditAnywhere, Category = "XS|Combat")
	FName Attack1SocketName;

	UPROPERTY(EditAnywhere, Category = "XS|Combat")
	FName Attack2SocketName;

	UPROPERTY(EditAnywhere, Category = "XS|Combat")
	FName Attack3SocketName;

	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
	
	
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "XS|Attributes")
	TSubclassOf<UGameplayEffect> DefaultPrimaryAttributes;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "XS|Attributes")
	TSubclassOf<UGameplayEffect> DefaultSecondaryAttributes;

	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category = "XS|Attributes")
	TSubclassOf<UGameplayEffect> DefaultVitalAttributes;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "XS|Combat")
	float BaseWalkSpeed = 600.f;
	
	void ApplyEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass, float Level) const;
	void InitializeDefaultAttributes() const;

	void AddCharacterAbilities();
	
	UFUNCTION(NetMulticast, Reliable)
	virtual void MulticastHandleDeath();
	
	bool bDead = false;
	
	// 角色死亡时，消亡，即更换材质
	void Dissolve();
	
	// 角色死亡时，调用的事件(UI消失)
	UFUNCTION(BlueprintImplementableEvent, Category = "XS|Dead")
	void DeadEvent();
	
	UFUNCTION(BlueprintImplementableEvent, Category = "XS|Material")
	void StartDissolveTimeline(UMaterialInstanceDynamic* DynamicMaterialInstance);
	
	UFUNCTION(BlueprintImplementableEvent, Category = "XS|Material")
	void StartWeaponDissolveTimeline(UMaterialInstanceDynamic* DynamicMaterialInstance);
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "XS|Material")
	TObjectPtr<UMaterialInstance> DissolveMaterialInstance;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "XS|Material")
	TObjectPtr<UMaterialInstance> WeaponDissolveMaterialInstance;
	
	UPROPERTY(VisibleAnywhere, Category = "XS|Niagara")
	TObjectPtr<UDebuffNiagaraComponent> DebuffNiagaraComponent;
private:

	UPROPERTY(EditAnywhere, Category = "XS|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;
	
	UPROPERTY(EditAnywhere, Category = "XS|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupPassiveAbilities;
	
	UPROPERTY(EditAnywhere, Category = "XS|Combat")
	TObjectPtr<UAnimMontage> HitReactMontage;
};
