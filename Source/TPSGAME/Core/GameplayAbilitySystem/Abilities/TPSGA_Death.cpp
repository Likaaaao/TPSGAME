// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/GameplayAbilitySystem/Abilities/TPSGA_Death.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AbilitySystemComponent.h"
#include "TPSGAME.h"
UTPSGA_Death::UTPSGA_Death()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerInitiated;
	//set tags
	FGameplayTagContainer Tags;
	Tags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.Death"), false));
	SetAssetTags(Tags);
	//set tigger data
	FAbilityTriggerData TriggerData;
	TriggerData.TriggerTag = FGameplayTag::RequestGameplayTag(FName("Event.Death"));
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(TriggerData);

}

void UTPSGA_Death::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle, 
	const FGameplayAbilityActorInfo* ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	const FGameplayEventData* TriggerEventData)
{
	if (!TriggerEventData) {
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	//Add Dead State Tag  | How to remove: const bool bIsDead = ASC && ASC->HasMatchingGameplayTag(DeadTag);
	const FGameplayTag DeadTag = FGameplayTag::RequestGameplayTag(TEXT("State.Dead"));
	UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo();
	if (HasAuthority(&ActivationInfo) && IsValid(ASC))
	{
		if (!ASC->HasMatchingGameplayTag(DeadTag))
		{
			ASC->AddLooseGameplayTag(
				DeadTag,
				1,
				EGameplayTagReplicationState::TagOnly
			);

			ASC->CancelAllAbilities(this);

			ACharacter* Character=Cast<ACharacter>(GetAvatarActorFromActorInfo());
			if (Character)
			{
                Character->GetCharacterMovement()->StopMovementImmediately();
				Character->GetCharacterMovement()->DisableMovement();
			}
		}
		UE_LOG(LogTPSGAME, Log, TEXT("[Death]You Are Dead"));
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}


void UTPSGA_Death::EndAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled)
{



	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}