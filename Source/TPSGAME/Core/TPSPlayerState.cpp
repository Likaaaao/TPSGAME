#include "Core/TPSPlayerState.h"

#include "AbilitySystemComponent.h"
#include "Core/GameplayAbilitySystem/AttributeSet/TPSGAMECharacterAttributeSet.h"
#include "Core/GameplayAbilitySystem/TPSAbilitySystemComponent.h"

ATPSPlayerState::ATPSPlayerState()
{
	ASC = CreateDefaultSubobject<UTPSAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	ASC->SetIsReplicated(true);
	ASC->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	// Same actor as the ASC: the ASC auto-registers default subobjects that are UAttributeSets.
	AttributeSet = CreateDefaultSubobject<UTPSGAMECharacterAttributeSet>(TEXT("AttributeSet"));


}

UAbilitySystemComponent* ATPSPlayerState::GetAbilitySystemComponent() const
{
	return ASC;
}

UTPSCharacterDataAsset* ATPSPlayerState::GetCharacterDataAsset() const
{
	return CharacterDataAsset;
}
