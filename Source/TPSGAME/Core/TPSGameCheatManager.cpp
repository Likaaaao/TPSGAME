#include "Core/TPSGameCheatManager.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "GameplayTagContainer.h"
#include "NativeGameplayTags.h"
#include "Core/TPSPlayerState.h"
#include "TPSGAMEPlayerController.h"
#include "GameFramework/PlayerController.h"
#include "TPSGAME.h"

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
	if (!ASC || Amount <= 0.f || !ASC->IsOwnerActorAuthoritative())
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
	if (Amount <= 0.f)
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
