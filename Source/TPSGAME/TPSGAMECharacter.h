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
 *  A simple player-controllable third person character
 *  Implements a controllable orbiting camera
 */
UCLASS(abstract)
class ATPSGAMECharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()
public:
	/** Constructor */
	ATPSGAMECharacter();


	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UCombatComponent* CombatComponent;
protected:

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* LookAction;

	/** Mouse Look Input Action */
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

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Sprint")
	float WalkSpeed = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Sprint")
	float SprintSpeed = 600.f;

	/** Replicated so the server simulates the same max speed the client predicted. */
	UPROPERTY(ReplicatedUsing = OnRep_bSprinting)
	bool bSprinting = false;

	void OnSprintStarted();

	void OnSprintEnded();

	UFUNCTION()
	void OnRep_bSprinting();

	UFUNCTION(Server, Reliable)
	void Server_SetSprinting(bool bNewSprinting);

	/** Writes SprintSpeed or WalkSpeed into the movement component. */
	void ApplySprintSpeed();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	UPROPERTY(EditAnywhere, Category = "GAS|Input")
	FGameplayTag Skill1Tag;
	UPROPERTY(EditAnywhere, Category = "GAS|Input")
	FGameplayTag Skill2Tag;
	UPROPERTY(EditAnywhere, Category = "GAS|Input")
	FGameplayTag Skill3Tag;
	UPROPERTY(EditAnywhere, Category = "GAS|Input")
	FGameplayTag AttackTag;

	void OnSkill1Pressed();
	void OnSkill2Pressed();
	void OnSkill3Pressed();
	void OnAttackPressed();

	void TryActivateSkillByTag(FGameplayTag Tag);
public:
	

	void SetDashTrail(TSubclassOf<UTPSGA_Dash> AbilityClass);

	void ApplyDashTrail(TSubclassOf<UTPSGA_Dash> AbilityClass);

	UFUNCTION(NetMulticast, Unreliable)
	void MulticastDashTrail(TSubclassOf<UTPSGA_Dash> AbilityClass);

	UPROPERTY(Transient)
	TObjectPtr<UTPSDashTrailComponent> DashTrail;

	virtual void BeginPlay() override;

	/**
	 * IAbilitySystemInterface: the ASC lives on PlayerState, the Pawn just forwards.
	 * Needed by the Gameplay Debugger, by ability tasks and by blueprints that look the ASC
	 * up from the Pawn.
	 */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

protected:

	/** Initialize input action bindings */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void InitAbilitySystem();

protected:

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

public:

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

	virtual void PossessedBy(AController* NewController) override;

	virtual void OnRep_PlayerState() override;



public:

	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }

	FORCEINLINE class UCombatComponent* GetCombatComponent() const { return CombatComponent; }

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UTPSCameraFeelComponent> CameraFeel;

	/** 技能用：追加 FOV，转发给 CameraFeel。 */
	UFUNCTION(BlueprintCallable, Category = "Camera|Feel")
	void SetExternalFOVBonus(float InBonus, bool bAdditive = false);
};

