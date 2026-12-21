// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/GameplayAbilitySystem/Abilities/TPSGA_HitReact.h"
#include "AbilitySystemComponent.h"
#include "TPSGAME.h"
UTPSGA_HitReact::UTPSGA_HitReact()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;
	//set tags
	FGameplayTagContainer Tags;
	Tags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.HitReact"), false));
	SetAssetTags(Tags);
	//set tigger data
	FAbilityTriggerData TriggerData;
	TriggerData.TriggerTag= FGameplayTag::RequestGameplayTag(FName("Event.HitReact"));
    TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(TriggerData);

}

void UTPSGA_HitReact::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData) 
{
	if (!TriggerEventData) {
		EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
		return;
	}
	//const float Damage = TriggerEventData->EventMagnitude;

	UAbilitySystemComponent* ASC =GetAbilitySystemComponentFromActorInfo();

	if (HasAuthority(&ActivationInfo) && IsValid(ASC)) {
		ASC->ExecuteGameplayCue(
			FGameplayTag::RequestGameplayTag(
				FName("GameplayCue.HitReact.Flash"))
		);
	}

	UE_LOG(LogTPSGAME, Log,
		TEXT("[HitReact] Received Damage: %f"), TriggerEventData->EventMagnitude);

	EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
}

void UTPSGA_HitReact::EndAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled) 
{

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}