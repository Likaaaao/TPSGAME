#include "Core/TPSGameMode.h"

#include "Core/TPSPlayerState.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

ATPSGameMode::ATPSGameMode()
{
	// The single most important line in G1:
	// without it the engine spawns the default APlayerState and ATPSPlayerState never exists.
	// StaticClass() get the class (UClass)
	PlayerStateClass = ATPSPlayerState::StaticClass();

	// Hard-coded asset paths are temporary so the pawn and controller behave exactly like
	// the template. G2 replaces these with a data asset reference (architecture rule C6).
	static ConstructorHelpers::FClassFinder<APawn> PawnBPClass(
		TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PawnBPClass.Succeeded())
	{
		DefaultPawnClass = PawnBPClass.Class;
	}

	static ConstructorHelpers::FClassFinder<APlayerController> PCClass(
		TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonPlayerController"));
	if (PCClass.Succeeded())
	{
		PlayerControllerClass = PCClass.Class;
	}
}

void ATPSGameMode::StartPlay()
{
	Super::StartPlay();

	// GameMode only exists on the server, so this timer is server logic by construction.
	GetWorldTimerManager().SetTimer(
		CounterTimerHandle, this, &ATPSGameMode::ServerTickCounter, 1.f, /*bLoop=*/true);
}

void ATPSGameMode::ServerTickCounter()
{
	AGameStateBase* GS = GameState;
	if (!GS)
	{
		return;
	}

	for (APlayerState* PS : GS->PlayerArray)
	{
		if (ATPSPlayerState* TPSPS = Cast<ATPSPlayerState>(PS))
		{
			TPSPS->SetDebugCounter(TPSPS->GetDebugCounter() + 1);
		}
	}
}
