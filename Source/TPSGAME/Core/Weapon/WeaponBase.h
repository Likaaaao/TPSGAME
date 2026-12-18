// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponBase.generated.h"

UCLASS()
class TPSGAME_API AWeaponBase : public AActor
{
	GENERATED_BODY()
	
public:	
	AWeaponBase();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Damage")
	float BaseDamage = 20.0f;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly , Category = "Weapon")
	TObjectPtr<USkeletalMeshComponent> WeaponMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|HitDetection")
	FName TraceSocketName = TEXT("TraceSocket");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|HitDetection")
	float TraceRadius = 10.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Weapon|HitDetection")
	FVector PreviousSocketLocation;

	UPROPERTY(BlueprintReadOnly,Category = "Weapon|HitDetection")
	bool bIsDetecting = false;

	UPROPERTY(BlueprintReadOnly, Category = "Weapon|HitDetection")
	TArray<TObjectPtr<AActor>> HitActors;

public:
	virtual void AttackHitDetectionStarted();

	virtual void AttackHitDetectionEnded();

	virtual void AttackHitDetection();

	USkeletalMeshComponent* GetWeaponMesh() const;
protected:
	virtual void BeginPlay() override;
};
