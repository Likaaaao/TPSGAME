// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"


class AWeaponBase;
class UGameplayEffect;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TPSGAME_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()
public:	
	// Sets default values for this component's properties
	UCombatComponent();

	virtual void GetLifetimeReplicatedProps(
		TArray<FLifetimeProperty>& OutLifetimeProps
	) const override;
public:
	UPROPERTY(EditDefaultsOnly, Category = "Combat|Weapon")
	FName WeaponAttachSocketName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,Category = "Combat|Damage")
	TSubclassOf<UGameplayEffect> DamageEffectClass;

protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat|Weapon")
	TSubclassOf<AWeaponBase> DefaultWeaponClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, ReplicatedUsing = OnRep_Weapons, Category = "Combat|Weapon")
	TArray<TObjectPtr<AWeaponBase>> Weapons;

	//equip but not equip on hand
	UPROPERTY(ReplicatedUsing = OnRep_WeaponDrawn)
	bool bWeaponDrawn = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, ReplicatedUsing = OnRep_CurrentWeaponIndex, Category = "Combat|Weapon")
	int32 CurrentWeaponIndex= INDEX_NONE;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnRep_Weapons();

	UFUNCTION()
	void OnRep_WeaponDrawn();

	UFUNCTION()
	void OnRep_CurrentWeaponIndex();
public:	


	AWeaponBase* GetCurrentWeapon() const;
	//equip
	void EquipWeapon(int32 WeaponIndex);

	void EquipNextWeapon();

	void UnEquipWeapon();

	//attack

	void AttackHitDetectionStarted();

	void AttackHitDetectionEnded();

	void AttackHitDetection();

	void ApplyDamageToTarget(const FHitResult& Hit,float DamageAmount);



};
