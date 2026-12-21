#include "Core/TPSGameCheatManager.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "GameplayTagContainer.h"
#include "NativeGameplayTags.h"
#include "Core/TPSPlayerState.h"
#include "Core/GameplayAbilitySystem/AttributeSet/TPSGAMECharacterAttributeSet.h"
#include "TPSGAMEPlayerController.h"
#include "TPSGAMECharacter.h"
#include "GameFramework/PlayerController.h"
#include "TPSGAME.h"
#include "UObject/UnrealType.h"

// Same tag GE_Damage reads as its SetByCaller magnitude.
UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Data_Damage, "Data.Damage");

namespace
{
	// Debug-only hardcoded path: the cheat manager has no blueprint to hold a class reference.
	const TCHAR* GPendingDamageEffectPath = TEXT("/Game/GameplayAbilitySystem/GE/GE_Damage.GE_Damage_C");
}

UAbilitySystemComponent* UTPSGameCheatManager::GetPlayerAbilitySystem() const
{
	APlayerController* PC = GetOuterAPlayerController();
	if (!PC)
	{
		return nullptr;
	}

	ATPSPlayerState* PS = PC->GetPlayerState<ATPSPlayerState>();
	return PS ? PS->GetAbilitySystemComponent() : nullptr;
}

void UTPSGameCheatManager::ApplyDebugDamage(UAbilitySystemComponent* ASC, float Amount, AActor* SourceObject)
{
	if (!ASC || !FMath::IsFinite(Amount) || Amount <= 0.f || !ASC->IsOwnerActorAuthoritative())
	{
		return;
	}

	UClass* EffectClass = LoadClass<UGameplayEffect>(nullptr, GPendingDamageEffectPath);
	if (!EffectClass)
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[TPSDamage] GE_Damage not found at %s"), GPendingDamageEffectPath);
		return;
	}

	FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
	Context.AddSourceObject(SourceObject);

	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(EffectClass, 1.f, Context);
	if (!SpecHandle.IsValid())
	{
		return;
	}

	SpecHandle.Data->SetSetByCallerMagnitude(TAG_Data_Damage, Amount);
	ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());

	UE_LOG(LogTPSGAME, Log, TEXT("[TPSDamage] applied %.1f"), Amount);
}

void UTPSGameCheatManager::TPSDamage(float Amount)
{
	if (!FMath::IsFinite(Amount) || Amount <= 0.f)
	{
		return;
	}

	APlayerController* PC = GetOuterAPlayerController();
	UAbilitySystemComponent* ASC = GetPlayerAbilitySystem();

	if (!PC || !ASC)
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[TPSDamage] skipped: PC or ASC is null"));
		return;
	}

	// Server window: the ASC is authoritative, apply right here.
	if (ASC->IsOwnerActorAuthoritative())
	{
		ApplyDebugDamage(ASC, Amount, PC->GetPawn());
		return;
	}

	// Client window: route the request to the server through the player controller.
	if (ATPSGAMEPlayerController* TPSPC = Cast<ATPSGAMEPlayerController>(PC))
	{
		TPSPC->Server_DebugDamage(Amount);
	}
	else
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[TPSDamage] client has no ATPSGAMEPlayerController, cannot forward"));
	}
}

void UTPSGameCheatManager::TPSHealth(float Amount)
{
	ModifyDebugAttribute(TEXT("Health"), Amount);
}

void UTPSGameCheatManager::TPSShield(float Amount)
{
	ModifyDebugAttribute(TEXT("Shield"), Amount);
}

void UTPSGameCheatManager::TPSRevive()
{
	UAbilitySystemComponent* ASC = GetPlayerAbilitySystem();
	if (!ASC)
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[TPSRevive] skipped: ASC is null"));
		return;
	}

	if (ASC->IsOwnerActorAuthoritative())
	{
		ApplyDebugRevive(ASC);
		return;
	}

	if (ATPSGAMEPlayerController* TPSPC = Cast<ATPSGAMEPlayerController>(GetOuterAPlayerController()))
	{
		TPSPC->Server_DebugRevive();
	}
	else
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[TPSRevive] client has no ATPSGAMEPlayerController, cannot forward"));
	}
}

void UTPSGameCheatManager::ApplyDebugRevive(UAbilitySystemComponent* ASC)
{
	if (!IsValid(ASC) || !ASC->IsOwnerActorAuthoritative())
	{
		return;
	}

	ATPSGAMECharacter* Character = Cast<ATPSGAMECharacter>(ASC->GetAvatarActor());
	if (!IsValid(Character))
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[TPSRevive] skipped: invalid character"));
		return;
	}

	Character->Revive();
}

void UTPSGameCheatManager::ModifyDebugAttribute(FName AttributeName, float Amount)
{
	if (!FMath::IsFinite(Amount) || Amount == 0.f)
	{
		return;
	}

	UAbilitySystemComponent* ASC = GetPlayerAbilitySystem();
	if (!ASC)
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[TPS%s] skipped: ASC is null"), *AttributeName.ToString());
		return;
	}
	if (!ASC->IsOwnerActorAuthoritative())
	{
		if (ATPSGAMEPlayerController* TPSPC = Cast<ATPSGAMEPlayerController>(GetOuterAPlayerController()))
		{
			TPSPC->Server_DebugAttribute(AttributeName, Amount);
		}
		else
		{
			UE_LOG(LogTPSGAME, Warning, TEXT("[TPS%s] client has no ATPSGAMEPlayerController, cannot forward"), *AttributeName.ToString());
		}
		return;
	}
	ApplyDebugAttribute(ASC, AttributeName, Amount);
}

void UTPSGameCheatManager::ApplyDebugAttribute(UAbilitySystemComponent* ASC, FName AttributeName, float Amount)
{
	if (!ASC || !ASC->IsOwnerActorAuthoritative() || !FMath::IsFinite(Amount) || Amount == 0.f)
	{
		return;
	}
	if (AttributeName != TEXT("Health") && AttributeName != TEXT("Shield"))
	{
		return;
	}

	// Attribute accessors are protected in this project's AttributeSet.
	const FGameplayAttribute Attribute(FindFProperty<FProperty>(UTPSGAMECharacterAttributeSet::StaticClass(), AttributeName));
	if (!Attribute.IsValid() || !ASC->HasAttributeSetForAttribute(Attribute))
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[TPS%s] skipped: attribute is unavailable"), *AttributeName.ToString());
		return;
	}

	const float OldValue = ASC->GetNumericAttribute(Attribute);
	float NewValue = FMath::Max(0.f, OldValue + Amount);
	if (AttributeName == TEXT("Health"))
	{
		const FGameplayAttribute MaxHealthAttribute(FindFProperty<FProperty>(UTPSGAMECharacterAttributeSet::StaticClass(), TEXT("MaxHealth")));
		if (!MaxHealthAttribute.IsValid() || !ASC->HasAttributeSetForAttribute(MaxHealthAttribute))
		{
			return;
		}
		NewValue = FMath::Min(NewValue, FMath::Max(0.f, ASC->GetNumericAttribute(MaxHealthAttribute)));
	}
	if (!FMath::IsFinite(NewValue) || !FMath::IsFinite(NewValue - OldValue))
	{
		return;
	}

	ASC->ApplyModToAttribute(Attribute, EGameplayModOp::Additive, NewValue - OldValue);
	UE_LOG(LogTPSGAME, Log, TEXT("[TPS%s] %.1f -> %.1f"),
		*AttributeName.ToString(), OldValue, ASC->GetNumericAttribute(Attribute));
}

void UTPSGameCheatManager::TPSAbility(const FString& TagName)
{
	UAbilitySystemComponent* ASC = GetPlayerAbilitySystem();
	if (!ASC)
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[TPSAbility] skipped: ASC is null"));
		return;
	}

	const FGameplayTag Tag = FGameplayTag::RequestGameplayTag(FName(*TagName), /*ErrorIfNotFound=*/false);
	if (!Tag.IsValid())
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[TPSAbility] unknown tag: %s"), *TagName);
		return;
	}

	FGameplayTagContainer TagContainer;
	TagContainer.AddTag(Tag);

	const bool bActivated = ASC->TryActivateAbilitiesByTag(TagContainer);
	UE_LOG(LogTPSGAME, Log, TEXT("[TPSAbility] %s -> %s"),
		*TagName, bActivated ? TEXT("activated") : TEXT("no ability matched"));
}
