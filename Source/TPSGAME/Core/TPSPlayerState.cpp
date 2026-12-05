#include "Core/TPSPlayerState.h"
#include "AbilitySystemComponent.h" 
#include "Core/GameplayAbilitySystem/AttributeSet/TPSGAMECharacterAttributeSet.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"

ATPSPlayerState::ATPSPlayerState()
{
	// PlayerState does not tick by default; G1 needs it for the on-screen readout.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	// The counter changes every second, so raise the net update rate to keep the client in step.
	SetNetUpdateFrequency(30.f);

	ASC =CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	ASC->SetIsReplicated(true);
	ASC->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	// AttributeSet
	AttributeSet=CreateDefaultSubobject<UTPSGAMECharacterAttributeSet>(TEXT("AttributeSet"));

}

void ATPSPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Register the property for replication. Without this line the value stays server-only.
	DOREPLIFETIME(ATPSPlayerState, DebugCounter);
}

UAbilitySystemComponent* ATPSPlayerState::GetAbilitySystemComponent() const
{
	return ASC;
}

void ATPSPlayerState::SetDebugCounter(int32 NewValue)
{
	DebugCounter = NewValue;
}

void ATPSPlayerState::OnRep_DebugCounter(int32 OldValue)
{
	// Fires on the client each time a new value arrives. Log it next to the on-screen text.
	UE_LOG(LogTemp, Log, TEXT("[TPS][PlayerState] DebugCounter %d -> %d"), OldValue, DebugCounter);
}

void ATPSPlayerState::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!GEngine)
	{
		return;
	}

	// Only draw for the locally controlled player, otherwise every PlayerState would print.
	const APlayerController* PC = Cast<APlayerController>(GetOwner());
	if (!PC || !PC->IsLocalController())
	{
		return;
	}

	GEngine->AddOnScreenDebugMessage(
		1, 0.f, FColor::Yellow,
		FString::Printf(TEXT("[%s] DebugCounter = %d"),
			HasAuthority() ? TEXT("SERVER") : TEXT("CLIENT"),
			DebugCounter));
}
