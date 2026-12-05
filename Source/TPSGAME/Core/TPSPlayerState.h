// G1 / Connection baseline: one replicated value plus an on-screen readout.
#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "TPSPlayerState.generated.h"

class UAbilitySystemComponent;
class UTPSGAMECharacterAttributeSet;
/**
 * Per-player state.
 * G1 holds a single debug counter; G2 attaches the ASC and the AttributeSet to this class.
 */
UCLASS()
class TPSGAME_API ATPSPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ATPSPlayerState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(BlueprintReadOnly, Category = "ASC")
	TObjectPtr<UAbilitySystemComponent> ASC;

	UPROPERTY()
	TObjectPtr<UTPSGAMECharacterAttributeSet> AttributeSet;






	//--------Debug--------//
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_DebugCounter, Category = "TPS|Debug")
	int32 DebugCounter = 0;

	UFUNCTION(BlueprintPure, Category = "TPS|Debug")
	int32 GetDebugCounter() const { return DebugCounter; }

	/** Call on the server only. */
	void SetDebugCounter(int32 NewValue);

protected:
	UFUNCTION()
	void OnRep_DebugCounter(int32 OldValue);
	//--------Debug--------//
};
