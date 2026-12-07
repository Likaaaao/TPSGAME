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
class UInputAction;
class UAbilitySystemComponent;
class UGameplayEffect;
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

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
public:

	UPROPERTY(EditAnywhere, Category="GAS|InitStats")
	TSubclassOf<UGameplayEffect>InitStatsEffect;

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

protected:
	UPROPERTY(EditAnywhere, Category = "GAS|Input")
	FGameplayTag Skill1Tag;
	UPROPERTY(EditAnywhere, Category = "GAS|Input")
	FGameplayTag Skill2Tag;
	UPROPERTY(EditAnywhere, Category = "GAS|Input")
	FGameplayTag Skill3Tag;

	void OnSkill1Pressed();
	void OnSkill2Pressed();
	void OnSkill3Pressed();

	void TryActivateSkillByTag(FGameplayTag Tag);
public:

	/** Constructor */
	ATPSGAMECharacter();	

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

	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};

