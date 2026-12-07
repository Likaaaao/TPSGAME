#include "Core/TPSGameMode.h"

#include "Core/TPSPlayerState.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "UObject/ConstructorHelpers.h"

ATPSGameMode::ATPSGameMode()
{
	// The engine spawns the class named here; without this line ATPSPlayerState never exists.
	// A blueprint child (BP_TPSPlayerState) overrides it when one is set in the game mode blueprint.
	PlayerStateClass = ATPSPlayerState::StaticClass();

	// Hard-coded asset paths keep the pawn and controller identical to the template.
	// They will move to a data asset once hero selection exists.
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
