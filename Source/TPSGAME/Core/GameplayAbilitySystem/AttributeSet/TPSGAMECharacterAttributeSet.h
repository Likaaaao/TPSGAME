#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "TPSGAMECharacterAttributeSet.generated.h"

/**
 * Replicated attributes hold long-lived state; Meta attributes are a one-shot pipe
 * that carries "this hit's damage" from a GameplayEffect to PostGameplayEffectExecute.
 */
UCLASS()
class TPSGAME_API UTPSGAMECharacterAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UTPSGAMECharacterAttributeSet();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;

	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

protected:
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, Category = "Attributes", meta = (AllowPrivateAccess = "true"))
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS_BASIC(UTPSGAMECharacterAttributeSet, Health);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "Attributes", meta = (AllowPrivateAccess = "true"))
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS_BASIC(UTPSGAMECharacterAttributeSet, MaxHealth);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MoveSpeed, Category = "Attributes", meta = (AllowPrivateAccess = "true"))
	FGameplayAttributeData MoveSpeed;
	ATTRIBUTE_ACCESSORS_BASIC(UTPSGAMECharacterAttributeSet, MoveSpeed);

	UPROPERTY(BlueprintReadOnly, Category = "Attributes", meta = (AllowPrivateAccess = "true"))
	FGameplayAttributeData IncomingDamage;
	ATTRIBUTE_ACCESSORS_BASIC(UTPSGAMECharacterAttributeSet, IncomingDamage);

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Shield ,Category = "Attributes", meta = (AllowPrivateAccess = "true"))
	FGameplayAttributeData Shield;
	ATTRIBUTE_ACCESSORS_BASIC(UTPSGAMECharacterAttributeSet, Shield);
public:
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue);

    UFUNCTION()
    void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);

	UFUNCTION()
    void OnRep_MoveSpeed(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Shield(const FGameplayAttributeData& OldValue);
};
