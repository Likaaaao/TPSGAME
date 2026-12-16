// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/GameplayAbilitySystem/Abilities/TPSGA_Attack.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "TPSGAME.h"
UTPSGA_Attack::UTPSGA_Attack()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;


}

void UTPSGA_Attack::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	const FGameplayEventData* TriggerEventData)
{
	AActor* Avatar = GetAvatarActorFromActorInfo();
	if(!Avatar) {
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	if (!AttackMontage) {
		UE_LOG(LogTPSGAME, Warning,TEXT("[GA_Attack] AttackMontage is null"));
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
	}
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo)) {
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	AttackTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this,
		NAME_None,
		AttackMontage,
		1.0f,       // 播放倍率
		NAME_None,  // 起始 Section
		true,       // 技能结束时停止 Montage
		1.0f,       // RootMotion 位移倍率
		0.0f,       // 起始播放时间
		true
	);
	if (!AttackTask) {
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	//bind callback
	AttackTask->OnCompleted.AddDynamic(this, &UTPSGA_Attack::OnAttackCompleted);
    AttackTask->OnInterrupted.AddDynamic(this, &UTPSGA_Attack::OnAttackInterrupted);
	AttackTask->OnCancelled.AddDynamic(this, &UTPSGA_Attack::OnAttackCancelled);

	AttackTask->ReadyForActivation();
}

void UTPSGA_Attack::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	AttackTask= nullptr;
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UTPSGA_Attack::OnAttackCompleted()
{
	UE_LOG(LogTPSGAME, Log, TEXT("OnAttackCompleted"));
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UTPSGA_Attack::OnAttackInterrupted()
{
	UE_LOG(LogTPSGAME, Log, TEXT("OnAttackInterrupted"));
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}

void UTPSGA_Attack::OnAttackCancelled()
{
	UE_LOG(LogTPSGAME, Log, TEXT("OnAttackCancelled"));
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, true);
}
