// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/GameplayAbilitySystem/TPSAbilitySystemComponent.h"
#include "Core/TPSPlayerState.h"
#include "Core/DataAsset/TPSCharacterDataAsset.h" 
#include "Abilities/GameplayAbility.h"
#include "TPSGAME.h"

UTPSAbilitySystemComponent::UTPSAbilitySystemComponent()
{
	
}

void UTPSAbilitySystemComponent::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor)
{
	Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);
	if (!IsOwnerActorAuthoritative()) {
		return;
	}
	if (GetSpawnedAttributes().Num() == 0)
	{
		if (AActor* Owner = GetOwner())
		{
			TArray<UObject*> ChildObjects;
			GetObjectsWithOuter(Owner, ChildObjects, EGetObjectsFlags::None, RF_NoFlags, EInternalObjectFlags::Garbage);

			for (UObject* Child : ChildObjects)
			{
				if (UAttributeSet* Set = Cast<UAttributeSet>(Child))
				{
					AddSpawnedAttribute(Set);
				}
			}

		}
	}

	GrantDefaultAbilities();
	ApplyInitStats();

}

void UTPSAbilitySystemComponent::GrantDefaultAbilities()
{
	if (!IsOwnerActorAuthoritative()|| bGranted)
	{
		return;
	}
	if (const ATPSPlayerState* PS = Cast<ATPSPlayerState>(GetOwner())) {
		if (const UTPSCharacterDataAsset* DA = PS->GetCharacterDataAsset()) {
			if (DA && DA->Abilities.Num() > 0) {
				GrantAbilities(DA->Abilities);
				bGranted = true;
				return;
			}
		}
	}
	GrantAbilities(DefaultAbilities);
	bGranted = true;
}

void UTPSAbilitySystemComponent::ApplyInitStats()
{
	UE_LOG(LogTPSGAME, Warning, TEXT("[ASC] InitStats check: auth=%d applied=%d sets=%d"),
		IsOwnerActorAuthoritative() ? 1 : 0,
		bStatsApplied ? 1 : 0,
		GetSpawnedAttributes().Num());

	if (!IsOwnerActorAuthoritative()|| bStatsApplied)
	{
		return;
	}
	if (GetSpawnedAttributes().Num() == 0)
	{
		return;      
	}
	if (const ATPSPlayerState* PS = Cast<ATPSPlayerState>(GetOwner())) {
		if (const UTPSCharacterDataAsset* DA = PS->GetCharacterDataAsset()) {
			TSubclassOf<UGameplayEffect> Effect = DA->InitStatsEffect;
			if (Effect) {
				FGameplayEffectContextHandle context = MakeEffectContext();
				FGameplayEffectSpecHandle specHandle = MakeOutgoingSpec(Effect, 1.0f, context);
				if (!specHandle.IsValid()) {
					return;
				}
				ApplyGameplayEffectSpecToSelf(*specHandle.Data);
				bStatsApplied = true;

				UE_LOG(LogTPSGAME, Log, TEXT("[ASC] apply init stats %s"), *Effect->GetName());

				return;
			}
			UE_LOG(LogTPSGAME, Log, TEXT("[ASC] InitStatsEffect is null in %s"), *DA->GetName());
		}

	}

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
