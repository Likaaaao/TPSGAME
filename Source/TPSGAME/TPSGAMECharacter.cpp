// Copyright Epic Games, Inc. All Rights Reserved.

#include "TPSGAMECharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"

#include "Components/SkeletalMeshComponent.h"
#include "Core/GameplayAbilitySystem/AttributeSet/TPSGAMECharacterAttributeSet.h"
#include "Core/DataAsset/TPSCharacterDataAsset.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "Core/TPSPlayerState.h"
#include "Character/TPSCameraFeelComponent.h"
#include "Character/TPSDashTrailComponent.h"
#include "Core/GameplayAbilitySystem/Abilities/TPSGA_Dash.h"
#include "Core/Weapon/CombatComponent.h"
#include "Net/UnrealNetwork.h"
#include "TPSGAME.h"

ATPSGAMECharacter::ATPSGAMECharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Camera feel lives in its own component (FOV / offsets / shake); it ticks itself,
	// so the character no longer needs a Tick override.
	CameraFeel = CreateDefaultSubobject<UTPSCameraFeelComponent>(TEXT("CameraFeel"));

	//create a combat component
	CombatComponent = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComponent"));


}
void ATPSGAMECharacter::SetDashTrail(TSubclassOf<UTPSGA_Dash> AbilityClass)
{
	if (HasAuthority())
	{
		MulticastDashTrail(AbilityClass);
	}
	else if (IsLocallyControlled())
	{
		ApplyDashTrail(AbilityClass);
	}
}

void ATPSGAMECharacter::MulticastDashTrail_Implementation(TSubclassOf<UTPSGA_Dash> AbilityClass)
{
	// Autonomous proxies already play the predicted ability.
	if (HasAuthority() || !IsLocallyControlled())
	{
		ApplyDashTrail(AbilityClass);
	}
}

void ATPSGAMECharacter::ApplyDashTrail(TSubclassOf<UTPSGA_Dash> AbilityClass)
{
	if (GetNetMode() == NM_DedicatedServer)
	{
		return;
	}
	if (!DashTrail && AbilityClass)
	{
		DashTrail = NewObject<UTPSDashTrailComponent>(this);
		DashTrail->RegisterComponent();
	}
	if (DashTrail)
	{
		DashTrail->SetEffect(AbilityClass);
	}
}

void ATPSGAMECharacter::OnSkill1Pressed()
{
	TryActivateSkillByTag(Skill1Tag);
}

void ATPSGAMECharacter::OnSkill2Pressed()
{
	TryActivateSkillByTag(Skill2Tag);
}

void ATPSGAMECharacter::OnSkill3Pressed()
{
	TryActivateSkillByTag(Skill3Tag);
}

void ATPSGAMECharacter::OnAttackPressed()
{
	TryActivateSkillByTag(AttackTag);
}

void ATPSGAMECharacter::TryActivateSkillByTag(FGameplayTag Tag)
{
	if (!Tag.IsValid())
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[Input] skill tag is empty, check the blueprint"));
		return;
	}

	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC)
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[Input] ASC is null"));
		return;
	}

	FGameplayTagContainer TagContainer;
	TagContainer.AddTag(Tag);

	const bool bActivated = ASC->TryActivateAbilitiesByTag(TagContainer);
	UE_LOG(LogTPSGAME, Log, TEXT("[Input] %s -> %s"),
		*Tag.ToString(), bActivated ? TEXT("activated") : TEXT("no ability matched"));
}

void ATPSGAMECharacter::BeginPlay()
{
	Super::BeginPlay();

	InitAbilitySystem();
}

void ATPSGAMECharacter::EndPlay(EEndPlayReason::Type EndPlayReason)
{
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	FGameplayTag DeadTag = FGameplayTag::RequestGameplayTag(FName(TEXT("State.Dead")));
	if (ASC) {
		ASC->UnregisterGameplayTagEvent(
			DeathTagHandle,
			DeadTag,
			EGameplayTagEventType::NewOrRemoved
		);
	}
}

void ATPSGAMECharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATPSGAMECharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ATPSGAMECharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ATPSGAMECharacter::Look);

		// Gameplay Ability
		EnhancedInputComponent->BindAction(Skill1Action, ETriggerEvent::Started, this, &ATPSGAMECharacter::OnSkill1Pressed);
		EnhancedInputComponent->BindAction(Skill2Action, ETriggerEvent::Started, this, &ATPSGAMECharacter::OnSkill2Pressed);
		EnhancedInputComponent->BindAction(Skill3Action, ETriggerEvent::Started, this, &ATPSGAMECharacter::OnSkill3Pressed);
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &ATPSGAMECharacter::OnAttackPressed);

		// Sprint
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &ATPSGAMECharacter::OnSprintStarted);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &ATPSGAMECharacter::OnSprintEnded);

	}
	else
	{
		UE_LOG(LogTPSGAME, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}



void ATPSGAMECharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void ATPSGAMECharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void ATPSGAMECharacter::DoMove(float Right, float Forward)
{
	// 把左右输入交给相机组件，由它决定是否侧倾。
	if (CameraFeel)
	{
		CameraFeel->SetMoveInputRight(Right);
	}

	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void ATPSGAMECharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ATPSGAMECharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void ATPSGAMECharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

void ATPSGAMECharacter::InitAbilitySystem()
{
	ATPSPlayerState* PS = GetPlayerState<ATPSPlayerState>();
	if (!PS)
	{
		return;
	}

	UAbilitySystemComponent* ASC = PS->GetAbilitySystemComponent();
	if (!ASC)
	{
		return;
	}

	ASC->InitAbilityActorInfo(PS, this);
	//Bind Tag Changed Delegate Event
	if (!DeathTagHandle.IsValid())
	{
		const FGameplayTag DeadTag = FGameplayTag::RequestGameplayTag(FName(TEXT("State.Dead")));
		DeathTagHandle = ASC->RegisterAndCallGameplayTagEvent(
			DeadTag,
			FOnGameplayEffectTagCountChanged::FDelegate::CreateUObject(this, &ATPSGAMECharacter::OnDeathTagChanged),
			EGameplayTagEventType::NewOrRemoved
		);
	}
}

void ATPSGAMECharacter::OnDeathTagChanged(const FGameplayTag Tag,int32 NewCount)
{
	UE_LOG(LogTPSGAME,Log,TEXT("[DeathTag] Actor=%s Authority=%d Local=%d Tag=%s Count=%d"),
		*GetName(),HasAuthority() ? 1 : 0,IsLocallyControlled() ? 1 : 0,*Tag.ToString(),NewCount);

	USkeletalMeshComponent* CharacterMesh = GetMesh();
	UCapsuleComponent* Capsule = GetCapsuleComponent();
	UCharacterMovementComponent* Movement = GetCharacterMovement();

	if (!CharacterMesh || !Capsule || !Movement)
	{
		return;
	}

	if (NewCount > 0)
	{
		// Ignore repeated death updates.
		if (bDeathStateSaved)
		{
			return;
		}

		// Save the original state.
		MeshTransformBeforeDeath =CharacterMesh->GetRelativeTransform();
		MeshProfileBeforeDeath =CharacterMesh->GetCollisionProfileName();
		MeshResponsesBeforeDeath =CharacterMesh->GetCollisionResponseToChannels();
		MeshCollisionBeforeDeath =CharacterMesh->GetCollisionEnabled();
		CapsuleCollisionBeforeDeath =Capsule->GetCollisionEnabled();
		bDeathStateSaved = true;

		// Stop character movement.
		Movement->StopMovementImmediately();
		Movement->DisableMovement();
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		if (!CharacterMesh->GetPhysicsAsset())
		{
			return;
		}

		// Stop animation updates.
		CharacterMesh->bPauseAnims = true;

		// Enable ragdoll collision.
		CharacterMesh->SetCollisionProfileName(FName(TEXT("Ragdoll")));
		CharacterMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		CharacterMesh->SetCollisionResponseToChannel(ECC_Pawn,ECR_Ignore);
		CharacterMesh->SetCollisionResponseToChannel(ECC_Camera,ECR_Ignore);

		// Start full-body physics.
		CharacterMesh->SetEnableGravity(true);
		CharacterMesh->SetSimulatePhysics(true);
		CharacterMesh->SetAllBodiesSimulatePhysics(true);
		CharacterMesh->SetAllBodiesPhysicsBlendWeight(1.f);
		CharacterMesh->WakeAllRigidBodies();
	}
	else
	{
		// Restore only after entering death.
		if (!bDeathStateSaved)
		{
			return;
		}

		// Stop ragdoll physics.
		CharacterMesh->SetAllBodiesSimulatePhysics(false);
		CharacterMesh->SetSimulatePhysics(false);
		CharacterMesh->SetAllBodiesPhysicsBlendWeight(0.f);

		// Reattach the mesh to the capsule.
		CharacterMesh->AttachToComponent(Capsule,FAttachmentTransformRules::KeepRelativeTransform);
		CharacterMesh->SetRelativeTransform(MeshTransformBeforeDeath);

		// Restore collision settings.
		CharacterMesh->SetCollisionProfileName(MeshProfileBeforeDeath);
		CharacterMesh->SetCollisionResponseToChannels(MeshResponsesBeforeDeath);
		CharacterMesh->SetCollisionEnabled(MeshCollisionBeforeDeath);
		Capsule->SetCollisionEnabled(CapsuleCollisionBeforeDeath);

		// Resume animation and movement.
		CharacterMesh->bPauseAnims = false;
		Movement->StopMovementImmediately();
		Movement->SetMovementMode(MOVE_Walking);

		bDeathStateSaved = false;
	}
}

void ATPSGAMECharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	InitAbilitySystem();
}

void ATPSGAMECharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitAbilitySystem();
}

void ATPSGAMECharacter::Revive()
{
	if (!HasAuthority())
	{
		return;
	}
	//Init AtttributeSet With InitStats
	ATPSPlayerState* PS = GetPlayerState<ATPSPlayerState>();
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!PS || !ASC)
	{
		return;
	}

	const FGameplayTag DeadTag = FGameplayTag::RequestGameplayTag(FName(TEXT("State.Dead")));
	const bool bIsDead=ASC->HasMatchingGameplayTag(DeadTag);
	if (!bIsDead)
	{
		return;
	}

	const UTPSCharacterDataAsset* DA = PS->GetCharacterDataAsset();

	if (!DA || !DA->InitStatsEffect)
	{
		return;
	}

	ASC->ApplyGameplayEffectToSelf(
		DA->InitStatsEffect->GetDefaultObject<UGameplayEffect>(),
		1.f,
		ASC->MakeEffectContext()
	);

    ASC->RemoveLooseGameplayTag(DeadTag,1, EGameplayTagReplicationState::TagOnly);

}

void ATPSGAMECharacter::SetExternalFOVBonus(float InBonus, bool bAdditive)
{
	if (CameraFeel)
	{
		CameraFeel->SetExternalFOVBonus(InBonus, bAdditive);
	}
}

void ATPSGAMECharacter::OnSprintStarted()
{
	// Predict locally so the speed change is instant, then let the server agree.
	bSprinting = true;
	ApplySprintSpeed();

	if (!HasAuthority())
	{
		Server_SetSprinting(true);
	}
}

void ATPSGAMECharacter::OnSprintEnded()
{
	bSprinting = false;
	ApplySprintSpeed();

	if (!HasAuthority())
	{
		Server_SetSprinting(false);
	}
}

void ATPSGAMECharacter::Server_SetSprinting_Implementation(bool bNewSprinting)
{
	bSprinting = bNewSprinting;
	ApplySprintSpeed();
}

void ATPSGAMECharacter::OnRep_bSprinting()
{
	ApplySprintSpeed();
}

void ATPSGAMECharacter::ApplySprintSpeed()
{
	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->MaxWalkSpeed = bSprinting ? SprintSpeed : WalkSpeed;
	}
}

void ATPSGAMECharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ATPSGAMECharacter, bSprinting);
}

UAbilitySystemComponent* ATPSGAMECharacter::GetAbilitySystemComponent() const
{
	const ATPSPlayerState* PS = GetPlayerState<ATPSPlayerState>();
	return PS ? PS->GetAbilitySystemComponent() : nullptr;
}


