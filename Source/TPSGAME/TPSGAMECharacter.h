// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h" 
#include "Logging/LogMacros.h"
#include "TPSGAMECharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UTPSCameraFeelComponent;
class UTPSGA_Dash;
class UTPSDashTrailComponent;
class UInputAction;
class UAbilitySystemComponent;
class UGameplayEffect;
class UCombatComponent;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 * Third-person player character.
 * PlayerState owns the ASC.
 */
UCLASS(abstract)
class ATPSGAMECharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()
public:
	// --- Lifecycle ---
	ATPSGAMECharacter();

	virtual void BeginPlay() override;
	virtual void EndPlay(EEndPlayReason::Type EndPlayReason) override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

	// --- Replication ---
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// --- GAS access ---
	/** Returns the ASC from PlayerState. */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	// --- Components ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UCombatComponent* CombatComponent;

	// --- Camera feel ---
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UTPSCameraFeelComponent> CameraFeel;

	/** Passes the FOV adjustment to CameraFeel. */
	UFUNCTION(BlueprintCallable, Category = "Camera|Feel")
	void SetExternalFOVBonus(float InBonus, bool bAdditive = false);

	// --- Component getters ---
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	FORCEINLINE class UCombatComponent* GetCombatComponent() const { return CombatComponent; }

	// --- Blueprint and UI input ---
	/** Move right or forward. */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Adjust yaw and pitch. */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Start jumping. */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Stop jumping. */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

	// --- Dash trail ---
	/** Multicast on the server or predict locally. */
	void SetDashTrail(TSubclassOf<UTPSGA_Dash> AbilityClass);
	/** Apply the trail locally. */
	void ApplyDashTrail(TSubclassOf<UTPSGA_Dash> AbilityClass);

	/** Skip playback on the predicting client. */
	UFUNCTION(NetMulticast, Unreliable)
	void MulticastDashTrail(TSubclassOf<UTPSGA_Dash> AbilityClass);

	UPROPERTY(Transient)
	TObjectPtr<UTPSDashTrailComponent> DashTrail;

	// --- Revive ---
protected:
	bool bDeathStateSaved = false;

	FTransform MeshTransformBeforeDeath;

	FName MeshProfileBeforeDeath;

	FCollisionResponseContainer MeshResponsesBeforeDeath;

	ECollisionEnabled::Type MeshCollisionBeforeDeath =ECollisionEnabled::NoCollision;

	ECollisionEnabled::Type CapsuleCollisionBeforeDeath =ECollisionEnabled::QueryAndPhysics;
public:
	void Revive();
protected:
	// --- Input actions ---
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MouseLookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* Skill1Action;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* Skill2Action;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* Skill3Action;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* AttackAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* SprintAction;

	// --- Input bindings and callbacks ---
	/** Bind actions to callbacks. */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Handle movement input. */
	void Move(const FInputActionValue& Value);

	/** Handle look input. */
	void Look(const FInputActionValue& Value);

	// --- Ability input tags ---
	UPROPERTY(EditAnywhere, Category = "GAS|Input")
	FGameplayTag Skill1Tag;
	UPROPERTY(EditAnywhere, Category = "GAS|Input")
	FGameplayTag Skill2Tag;
	UPROPERTY(EditAnywhere, Category = "GAS|Input")
	FGameplayTag Skill3Tag;
	UPROPERTY(EditAnywhere, Category = "GAS|Input")
	FGameplayTag AttackTag;

	// --- Ability activation ---
	void OnSkill1Pressed();
	void OnSkill2Pressed();
	void OnSkill3Pressed();
	void OnAttackPressed();
	void TryActivateSkillByTag(FGameplayTag Tag);

	// --- Walk and sprint speeds ---
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Sprint")
	float WalkSpeed = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Sprint")
	float SprintSpeed = 600.f;

	// --- Sprint replication ---
	/** Sync sprint state across clients. */
	UPROPERTY(ReplicatedUsing = OnRep_bSprinting)
	bool bSprinting = false;

	void OnSprintStarted();

	void OnSprintEnded();

	UFUNCTION()
	void OnRep_bSprinting();

	UFUNCTION(Server, Reliable)
	void Server_SetSprinting(bool bNewSprinting);

	/** Apply the current speed limit. */
	void ApplySprintSpeed();

	// --- GAS setup ---
	/** Use PlayerState as owner and this character as avatar. */
	void InitAbilitySystem();

	// --- Delegate ---
	FDelegateHandle DeathTagHandle;
	
	void OnDeathTagChanged(const FGameplayTag Tag,int32 NewCount);


};

