// Per-player state: hosts the ASC and the AttributeSet.
#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "TPSPlayerState.generated.h"

class UAbilitySystemComponent;
class UTPSAbilitySystemComponent;
class UTPSGAMECharacterAttributeSet;
class UTPSCharacterDataAsset;

UCLASS()
class TPSGAME_API ATPSPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ATPSPlayerState();

	/** IAbilitySystemInterface: the ASC lives here, not on the Pawn. */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "ASC")
	TObjectPtr<UTPSAbilitySystemComponent> ASC;

	UPROPERTY()
	TObjectPtr<UTPSGAMECharacterAttributeSet> AttributeSet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Init")
	TObjectPtr<UTPSCharacterDataAsset> CharacterDataAsset;

	UTPSCharacterDataAsset* GetCharacterDataAsset() const;

};
