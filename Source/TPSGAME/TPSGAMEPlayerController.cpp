// Copyright Epic Games, Inc. All Rights Reserved.


#include "TPSGAMEPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "TPSGAME.h"
#include "Core/TPSGameCheatManager.h"
#include "Core/TPSPlayerState.h"
#include "AbilitySystemComponent.h"
#include "Widgets/Input/SVirtualJoystick.h"

ATPSGAMEPlayerController::ATPSGAMEPlayerController()
{
	// Debug console commands (TPSDamage / TPSAbility) live in this cheat manager.
	CheatClass = UTPSGameCheatManager::StaticClass();
}

void ATPSGAMEPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// A CheatManager is only created where an authoritative GameMode exists, which means
	// clients never get one. Force it here so debug commands also work in a client window.
	if (IsLocalPlayerController())
	{
		EnableCheats();
	}

	// only spawn touch controls on local player controllers
	if (IsLocalPlayerController() && ShouldUseTouchControls())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogTPSGAME, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
}

void ATPSGAMEPlayerController::Server_DebugDamage_Implementation(float Amount)
{
	UAbilitySystemComponent* ASC = nullptr;
	if (ATPSPlayerState* PS = GetPlayerState<ATPSPlayerState>())
	{
		ASC = PS->GetAbilitySystemComponent();
	}

	UTPSGameCheatManager::ApplyDebugDamage(ASC, Amount, GetPawn());
}

void ATPSGAMEPlayerController::Server_DebugAttribute_Implementation(FName AttributeName, float Amount)
{
	UAbilitySystemComponent* ASC = nullptr;
	if (ATPSPlayerState* PS = GetPlayerState<ATPSPlayerState>())
	{
		ASC = PS->GetAbilitySystemComponent();
	}

	UTPSGameCheatManager::ApplyDebugAttribute(ASC, AttributeName, Amount);
}

void ATPSGAMEPlayerController::Server_DebugRevive_Implementation()
{
	UAbilitySystemComponent* ASC = nullptr;
	if (ATPSPlayerState* PS = GetPlayerState<ATPSPlayerState>())
	{
		ASC = PS->GetAbilitySystemComponent();
	}

	UTPSGameCheatManager::ApplyDebugRevive(ASC);
}


void ATPSGAMEPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
}

bool ATPSGAMEPlayerController::ShouldUseTouchControls() const
{
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}
