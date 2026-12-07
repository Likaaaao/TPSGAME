// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/GameplayAbilitySystem/TPSAbilitySystemComponent.h"
#include "Abilities/GameplayAbility.h"
#include "TPSGAME.h"

UTPSAbilitySystemComponent::UTPSAbilitySystemComponent()
{
	
}

void UTPSAbilitySystemComponent::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor)
{
	Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);

	if (!IsOwnerActorAuthoritative() || bGranted)
	{
		return;
	}

	GrantDefaultAbilities();
	bGranted = true;
}

void UTPSAbilitySystemComponent::GrantDefaultAbilities()
{
	if (!IsOwnerActorAuthoritative())
	{
		return;
	}

	GrantAbilities(DefaultAbilities);
}

void UTPSAbilitySystemComponent::GrantAbility(TSubclassOf<UGameplayAbility> Ability)
{
	if (!IsOwnerActorAuthoritative() || !Ability)
	{
		return;
	}

	FGameplayAbilitySpec Spec(Ability, 1, INDEX_NONE, this);
	const FGameplayAbilitySpecHandle Handle = GiveAbility(Spec);

	if (Handle.IsValid())
	{
		GrantedAbilitiesSpecHandle.Add(Handle);
		UE_LOG(LogTPSGAME, Log, TEXT("[ASC] granted %s"), *Ability->GetName());
	}
	else
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[ASC] failed to grant %s"), *Ability->GetName());
	}
}

void UTPSAbilitySystemComponent::GrantAbilities(const TArray<TSubclassOf<UGameplayAbility>>& Abilities)
{
	for (const TSubclassOf<UGameplayAbility>& Ability : Abilities)
	{
		if (!Ability)
		{
			continue;
		}
		GrantAbility(Ability);
	}
}

void UTPSAbilitySystemComponent::RemoveAbility(const FGameplayAbilitySpecHandle& Handle)
{
	if (!IsOwnerActorAuthoritative() || !Handle.IsValid())
	{
		return;
	}

	const FGameplayAbilitySpec* Spec = FindAbilitySpecFromHandle(Handle);
	if (!Spec || !Spec->Ability)
	{
		return;
	}

	const FString ClassName = Spec->Ability->GetClass()->GetName();

	CancelAbilityHandle(Handle);
	ClearAbility(Handle);
	GrantedAbilitiesSpecHandle.Remove(Handle);

	UE_LOG(LogTPSGAME, Log, TEXT("[ASC] removed: %s"), *ClassName);
}
