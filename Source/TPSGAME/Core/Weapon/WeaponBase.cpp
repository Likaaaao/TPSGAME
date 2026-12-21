// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/Weapon/WeaponBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "Core/Weapon/CombatComponent.h"
#include "TPSGAME/TPSGAMECharacter.h"
#include "Net/UnrealNetwork.h"
#include "DrawDebugHelpers.h"
#include "TPSGAME.h"
// Sets default values
AWeaponBase::AWeaponBase()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	WeaponMesh= CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
    SetRootComponent(WeaponMesh);


}

void AWeaponBase::AttackHitDetectionStarted()
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) {
		return;
	}
	if (!IsValid(WeaponMesh)) {
		return;
	}
	if (!WeaponMesh->DoesSocketExist(TraceSocketName)) {
		return;
	}
	PreviousSocketLocation = WeaponMesh->GetSocketLocation(TraceSocketName);
	bIsDetecting = true;
	HitActors.Reset();

	UE_LOG(LogTPSGAME,Log,TEXT("[Weapon]AttackHitDetectionStarted"));
}

void AWeaponBase::AttackHitDetectionEnded()
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) {
		return;
	}
	bIsDetecting = false;
	PreviousSocketLocation= FVector::ZeroVector;
	HitActors.Reset();

}

void AWeaponBase::AttackHitDetection() 
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) {
		return;
	}
	if (!bIsDetecting) {
		return;
	}
	ATPSGAMECharacter* OwnerCharacter = Cast<ATPSGAMECharacter>(GetOwner());
	if (!IsValid(OwnerCharacter)) {
		return;
	}
	UCombatComponent* CombatComponent = OwnerCharacter->GetCombatComponent();
	if (!IsValid(CombatComponent)) {
		return;
	}

	FVector TraceLocation = WeaponMesh->GetSocketLocation(TraceSocketName);
	//Create SweepMultiByObjectType
	TArray<FHitResult> HitResults;

	FCollisionObjectQueryParams ObjectParams;
	ObjectParams.AddObjectTypesToQuery(ECC_Pawn);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.AddIgnoredActor(GetOwner());

	bool bHit=GetWorld()->SweepMultiByObjectType(
        HitResults,
		PreviousSocketLocation,
        TraceLocation,
        FQuat::Identity,
		ObjectParams,
		FCollisionShape::MakeSphere(TraceRadius),
		QueryParams);
	//Must Updata PreviousSocketLocation
	PreviousSocketLocation = TraceLocation;
	
	if (!bHit|| !bIsDetecting) {
		return;
	}
	//Deal Hit Taray
	for (const FHitResult& Hit : HitResults) {
		AActor* HitActor = Hit.GetActor();
		if (!IsValid(HitActor)) {
			continue;
		}
		if (HitActors.Contains(HitActor)) {
			continue;
		}
		HitActors.Add(HitActor);
		CombatComponent->ApplyDamageToTarget(Hit, BaseDamage);


		UE_LOG(LogTPSGAME, Log, TEXT("[Weapon]HitActor:%s"),*HitActor->GetName());
		DrawDebugPoint(GetWorld(),Hit.ImpactPoint,12.0f,FColor::Red,false,1.0f);
	}


	//UE_LOG(LogTPSGAME, Log, TEXT("[Weapon]AttackHitDetection"));
}
USkeletalMeshComponent* AWeaponBase::GetWeaponMesh() const
{
	return WeaponMesh;
}

// Called when the game starts or when spawned
void AWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	
}


