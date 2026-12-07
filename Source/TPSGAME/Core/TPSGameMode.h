// Project-wide GameMode: picks the PlayerState / Pawn / Controller classes.
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TPSGameMode.generated.h"

/**
 * Match flow (rounds, win/lose, spawn rules) will be added here later.
 * Keep it small until it is actually needed.
 */
UCLASS()
class TPSGAME_API ATPSGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATPSGameMode();
};
