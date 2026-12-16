// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "TPSGA_Attack.generated.h"

class UAnimMontage;
class UAbilityTask_PlayMontageAndWait;
/**
 * 
 */
UCLASS()
class TPSGAME_API UTPSGA_Attack : public UGameplayAbility
{
	GENERATED_BODY()
public:
	UTPSGA_Attack();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,category="Attack")
	TObjectPtr<UAnimMontage> AttackMontage;

	UPROPERTY(Transient)
    TObjectPtr<UAbilityTask_PlayMontageAndWait> AttackTask;

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, 
		const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(
        const FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo,
        bool bReplicateEndAbility,
        bool bWasCancelled) override;

	//Callback Function
	UFUNCTION()
	void OnAttackCompleted();

	UFUNCTION()
	void OnAttackInterrupted();
	
	UFUNCTION()
	void OnAttackCancelled();
};
