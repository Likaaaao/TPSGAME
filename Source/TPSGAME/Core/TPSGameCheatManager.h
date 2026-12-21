// Debug-only console commands. Lives here so gameplay classes stay clean.
//
// Usage (type in ANY PIE window, no prefix):
//   TPSDamage 20
//   TPSAbility Ability.Skill.Primary
//   TPSHealth 20   (negative values subtract)
//   TPSShield -20  (negative values subtract)
//
// How it reaches the server:
//   - server window: applied directly (ASC is authoritative)
//   - client window: damage/attributes use PlayerController RPCs; abilities use GAS routing
//
// Do NOT prefix with "ce": in the engine "CE" means "call a function on the Level Script Actor".
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CheatManager.h"
#include "TPSGameCheatManager.generated.h"

class AActor;
class UAbilitySystemComponent;

UCLASS()
class TPSGAME_API UTPSGameCheatManager : public UCheatManager
{
	GENERATED_BODY()

public:
	/** Apply damage to the local player's ASC. Magnitude via SetByCaller "Data.Damage". */
	UFUNCTION(Exec)
	void TPSDamage(float Amount);

	/** Add a signed amount to Health, clamped to [0, MaxHealth]. */
	UFUNCTION(Exec)
	void TPSHealth(float Amount);

	/** Add a signed amount to Shield, clamped to zero or greater. */
	UFUNCTION(Exec)
	void TPSShield(float Amount);

	/** Request a revive for the local player. */
	UFUNCTION(Exec)
	void TPSRevive();

	/** Activate every granted ability whose tags contain the given tag. */
	UFUNCTION(Exec)
	void TPSAbility(const FString& TagName);

	/**
	 * Applies GE_Damage to the given ASC. Must run where that ASC is authoritative,
	 * so both the cheat command (server) and Server_DebugDamage (client -> server) call it.
	 */
	static void ApplyDebugDamage(UAbilitySystemComponent* ASC, float Amount, AActor* SourceObject);

	/** Shared authoritative implementation for Health and Shield commands. */
	static void ApplyDebugAttribute(UAbilitySystemComponent* ASC, FName AttributeName, float Amount);

	/** Shared server entry for the command and player controller RPC. */
	static void ApplyDebugRevive(UAbilitySystemComponent* ASC);

private:
	void ModifyDebugAttribute(FName AttributeName, float Amount);
	UAbilitySystemComponent* GetPlayerAbilitySystem() const;
};
