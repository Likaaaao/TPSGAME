// G1 / Connection baseline: the rule holder.
// It picks the PlayerState class and drives one replicated debug value on the server.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TPSGameMode.generated.h"

/**
 * Project-wide GameMode.
 * G1 keeps it deliberately small: set PlayerStateClass, bump a replicated counter.
 * Match flow (rounds, win/lose) comes later; do not grow this class early.
 */
UCLASS()
class TPSGAME_API ATPSGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATPSGameMode();

	virtual void StartPlay() override;

protected:
	/** Server-only: add 1 to DebugCounter on every player, once per second. */
	void ServerTickCounter();

	FTimerHandle CounterTimerHandle;
};
