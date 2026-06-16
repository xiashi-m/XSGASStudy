// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "GameplayEffect.h"
#include "XSAttributeSet.generated.h"


#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

USTRUCT()
struct FEffectProperties
{
	GENERATED_BODY()

	FEffectProperties(){}

	FGameplayEffectContextHandle EffectContextHandle;

	UPROPERTY()
	UAbilitySystemComponent* SourceASC = nullptr;

	UPROPERTY()
	AActor* SourceAvatarActor = nullptr;

	UPROPERTY()
	AController* SourceController = nullptr;

	UPROPERTY()
	ACharacter* SourceCharacter = nullptr;

	UPROPERTY()
	UAbilitySystemComponent* TargetASC = nullptr;

	UPROPERTY()
	AActor* TargetAvatarActor = nullptr;

	UPROPERTY()
	AController* TargetController = nullptr;

	UPROPERTY()
	ACharacter* TargetCharacter = nullptr;
};

/**
 * 
 */
UCLASS()
class XSGASSTUDY_API UXSAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:
	UXSAttributeSet();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData &Data) override;
	void ShowFloatingText(const FEffectProperties& Props, float Damage, bool bBlock, bool bCriticalHit) const;
	void HandleIncomingDamage(const FEffectProperties& Props);
	void HandleIncomingXP(const FEffectProperties& Props);
	void Debuff(const FEffectProperties& Props);

	ATTRIBUTE_ACCESSORS(UXSAttributeSet, Strength);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, Intelligence);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, Resilience);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, Vigor);
	
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, Armor);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, ArmorPenetration);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, BlockChance);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, CriticalHitChance);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, CriticalHitDamage);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, CriticalHitResistance);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, HealthRegeneration);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, ManaRegeneration);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, MaxHealth);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, MaxMana);
	
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, Health);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, Mana);
	
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, IncomingDamage);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, AttributePoints);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, IncomingXP);
	
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, FireResistance);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, LightningResistance);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, ArcaneResistance);
	ATTRIBUTE_ACCESSORS(UXSAttributeSet, PhysicalResistance);
	
	
	
	/** 基础属性 */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Strength, Category = "XSGAS|Primary Attributes")
	FGameplayAttributeData Strength; // 力量
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Intelligence, Category = "XSGAS|Primary Attributes")
	FGameplayAttributeData Intelligence; // 智力
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Resilience, Category = "XSGAS|Primary Attributes")
	FGameplayAttributeData Resilience; // 韧性
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Vigor, Category = "XSGAS|Primary Attributes")
	FGameplayAttributeData Vigor; // 精力
	
	/** 次级属性 */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Armor, Category = "XSGAS|Secondary Attributes")
	FGameplayAttributeData Armor;	// 护甲
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_ArmorPenetration, Category = "XSGAS|Secondary Attributes")
	FGameplayAttributeData ArmorPenetration;	// 护甲穿透力
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_BlockChance, Category = "XSGAS|Secondary Attributes")
	FGameplayAttributeData BlockChance;	// 防御几率
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CriticalHitChance, Category = "XSGAS|Secondary Attributes")
	FGameplayAttributeData CriticalHitChance; // 暴击几率
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CriticalHitDamage, Category = "XSGAS|Secondary Attributes")
	FGameplayAttributeData CriticalHitDamage; // 暴击伤害
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CriticalHitResistance, Category = "XSGAS|Secondary Attributes")
	FGameplayAttributeData CriticalHitResistance; // 暴击抗性
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_HealthRegeneration, Category = "XSGAS|Secondary Attributes")
	FGameplayAttributeData HealthRegeneration; // 生命值再生
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_ManaRegeneration, Category = "XSGAS|Secondary Attributes")
	FGameplayAttributeData ManaRegeneration; // 法力值再生
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "XSGAS|Secondary Attributes")
	FGameplayAttributeData MaxHealth;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxMana, Category = "XSGAS|Secondary Attributes")
	FGameplayAttributeData MaxMana;
		
	/** 关键属性 */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, Category = "XSGAS|Vital Attributes")
	FGameplayAttributeData Health;
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Mana, Category = "Vital Attributes")
	FGameplayAttributeData Mana;
	
	/** Meta Attributes */
	UPROPERTY(BlueprintReadOnly, Category = "XSGAS|Meta Attributes")
	FGameplayAttributeData IncomingDamage;
	
	UPROPERTY(BlueprintReadOnly, Category = "XSGAS|Meta Attributes")
	FGameplayAttributeData AttributePoints;
	
	UPROPERTY(BlueprintReadOnly, Category = "XSGAS|Meta Attributes")
	FGameplayAttributeData IncomingXP;
	
	/*
* Resistance Attributes
*/

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_FireResistance, Category = "XSGAS|Resistance Attributes")
	FGameplayAttributeData FireResistance;
	
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_LightningResistance, Category = "XSGAS|Resistance Attributes")
	FGameplayAttributeData LightningResistance;

	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_ArcaneResistance, Category = "XSGAS|Resistance Attributes")
	FGameplayAttributeData ArcaneResistance;
	
	
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_PhysicalResistance, Category = "XSGAS|Resistance Attributes")
	FGameplayAttributeData PhysicalResistance;

	
	UFUNCTION()
	void OnRep_Strength(const FGameplayAttributeData& OldStrength) const;
	
	UFUNCTION()
	void OnRep_Armor(const FGameplayAttributeData& OldArmor) const;
	
	UFUNCTION()
	void OnRep_Intelligence(const FGameplayAttributeData& OldIntelligence) const;
	
	UFUNCTION()
	void OnRep_Resilience(const FGameplayAttributeData& OldResilience) const;
	
	UFUNCTION()
	void OnRep_Vigor(const FGameplayAttributeData& OldVigor) const;
	
	UFUNCTION()
	void OnRep_ArmorPenetration(const FGameplayAttributeData& OldArmorPenetration) const;
	
	UFUNCTION()
	void OnRep_BlockChance(const FGameplayAttributeData& OldBlockChance) const;
	
	UFUNCTION()
	void OnRep_CriticalHitChance(const FGameplayAttributeData& OldCriticalHitChance) const;
	
	UFUNCTION()
	void OnRep_CriticalHitDamage(const FGameplayAttributeData& OldCriticalHitDamage) const;
	
	UFUNCTION()
	void OnRep_CriticalHitResistance(const FGameplayAttributeData& OldCriticalHitResistance) const;
	
	UFUNCTION()
	void OnRep_HealthRegeneration(const FGameplayAttributeData& OldHealthRegeneration) const;
	
	UFUNCTION()
	void OnRep_ManaRegeneration(const FGameplayAttributeData& OldManaRegeneration) const;
	
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth) const;
	
	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana) const;
	
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldHealth) const;
	
	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& OldMana) const;
	
	
	UFUNCTION()
	void OnRep_FireResistance(const FGameplayAttributeData& OldFireResistance) const;
	
	UFUNCTION()
	void OnRep_LightningResistance(const FGameplayAttributeData& OldLightningResistance) const;
	
	UFUNCTION()
	void OnRep_ArcaneResistance(const FGameplayAttributeData& OldArcaneResistance) const;
	
	UFUNCTION()
	void OnRep_PhysicalResistance(const FGameplayAttributeData& OldPhysicalResistance) const;
	
private:
	void SetEffectProperties(const FGameplayEffectModCallbackData& Data, FEffectProperties& Props) const;
	void SendXPEvent(const FEffectProperties& Props);
	bool bTopOffHealth = false;
	bool bTopOffMana = false;
};
