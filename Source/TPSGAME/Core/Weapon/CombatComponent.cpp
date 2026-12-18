// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/Weapon/CombatComponent.h"
#include "Core/Weapon/WeaponBase.h"
#include "GameFramework/Character.h"
#include "Components/SkeletalMeshComponent.h"
#include "TPSGAME/TPSGAMECharacter.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayEffect.h"
#include "GameplayTagContainer.h"

#include "Net/UnrealNetwork.h"
#include "TPSGAME.h"
// Sets default values for this component's properties
UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	//set Replication
	SetIsReplicatedByDefault(true);

	
}

void UCombatComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UCombatComponent,Weapons);
	DOREPLIFETIME(UCombatComponent,CurrentWeaponIndex);
	DOREPLIFETIME(UCombatComponent, bWeaponDrawn);

}


// Called when the game starts
void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	if (!GetOwner() || !GetOwner()->HasAuthority()) {
		return;
	}

	if (DefaultWeaponClass) {
		AWeaponBase* DefaultWeapon = GetWorld()->SpawnActor<AWeaponBase>(DefaultWeaponClass);
		if (DefaultWeapon) {
			const int32 NewIndex= Weapons.Add(DefaultWeapon);
			EquipWeapon(NewIndex);
		}

	}

	
}


void UCombatComponent::OnRep_Weapons()
{
	UE_LOG(LogTPSGAME, Log,
		TEXT("[Combat] OnRep_Weapons | Num: %d | Authority: %d"),
		Weapons.Num(),
		GetOwner()->HasAuthority());
}

void UCombatComponent::OnRep_WeaponDrawn()
{

}

void UCombatComponent::OnRep_CurrentWeaponIndex()
{
	UE_LOG(LogTPSGAME, Log,
		TEXT("[Combat] OnRep_Index | Index: %d | Authority: %d"),
		CurrentWeaponIndex,
		GetOwner()->HasAuthority());
}

AWeaponBase* UCombatComponent::GetCurrentWeapon() const
{
	if (!Weapons.IsValidIndex(CurrentWeaponIndex)) {
		return nullptr;
	}
	return Weapons[CurrentWeaponIndex].Get();
}

void UCombatComponent::EquipWeapon(int32 WeaponIndex)
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) {
		return;
	}
	if (!Weapons.IsValidIndex(WeaponIndex)) {
		UE_LOG(LogTPSGAME,Log,TEXT("[Combat]EquipWeapon:WeaponIndex is invalid.Invalid index:%d"), WeaponIndex);
		return;
	}
	AWeaponBase* CurrentWeapon = Weapons[WeaponIndex].Get();
	if (!IsValid(CurrentWeapon)) {
		return;
	}
	ACharacter* Character = Cast<ACharacter>(GetOwner());
	if (!Character) {
		return;
	}
    USkeletalMeshComponent* Mesh = Character->GetMesh();
	if(!Mesh) {
		return;
    }
	bool bAttached=CurrentWeapon->AttachToComponent(Mesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, WeaponAttachSocketName);
	if (!bAttached) {
		return;
	}
	CurrentWeapon->SetOwner(Character);

	CurrentWeaponIndex = WeaponIndex;
	UE_LOG(LogTPSGAME, Log, TEXT("[Combat]EquipWeapon:WeaponIndex index:%d"), WeaponIndex);
}

void UCombatComponent::EquipNextWeapon()
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) {
		return;
	}

}

void UCombatComponent::UnEquipWeapon()
{
	if (!GetOwner() || !GetOwner()->HasAuthority()) {
		return;
	}

}

void UCombatComponent::AttackHitDetectionStarted() {
	if (!GetOwner() || !GetOwner()->HasAuthority()) {
		return;
	}
	AWeaponBase* CurrentWeapon = GetCurrentWeapon();
	if (!IsValid(CurrentWeapon) ){
		return;
	}
	CurrentWeapon->AttackHitDetectionStarted();

}

void UCombatComponent::AttackHitDetectionEnded() {
	if (!GetOwner() || !GetOwner()->HasAuthority()) {
		return;
	}
	AWeaponBase* CurrentWeapon = GetCurrentWeapon();
	if (!IsValid(CurrentWeapon)) {
		return;
	}
	CurrentWeapon->AttackHitDetectionEnded();
}

void UCombatComponent::AttackHitDetection() {
	if (!GetOwner() || !GetOwner()->HasAuthority()) {
		return;
	}
	AWeaponBase* CurrentWeapon = GetCurrentWeapon();
	if (!IsValid(CurrentWeapon)) {
		return;
	}
	CurrentWeapon->AttackHitDetection();
}

void UCombatComponent::ApplyDamageToTarget(const FHitResult& Hit, float DamageAmount)
{
	ATPSGAMECharacter* SourceActor = Cast<ATPSGAMECharacter>(GetOwner());
	ATPSGAMECharacter* TargetActor = Cast<ATPSGAMECharacter>(Hit.GetActor());
	if (!IsValid(SourceActor) || !SourceActor->HasAuthority()) {
		return;
	}
	if (!IsValid(TargetActor) || TargetActor == SourceActor) {
		return;
	}
	if (!DamageEffectClass || DamageAmount <= 0.f) {
		return;
	}
	//Get Owner Asc
	UAbilitySystemComponent* SourceASC = SourceActor->GetAbilitySystemComponent();
	UAbilitySystemComponent* TargetASC = TargetActor->GetAbilitySystemComponent();
	if (!IsValid(SourceASC) || !IsValid(TargetASC)) {
		return;
	}
	//1.Make Effect Context
	FGameplayEffectContextHandle Context = SourceASC->MakeEffectContext();
	Context.AddHitResult(Hit);
	Context.AddSourceObject(GetCurrentWeapon());
    //2.Make Effect Spec
	FGameplayEffectSpecHandle SpecHandle= SourceASC->MakeOutgoingSpec(DamageEffectClass, 1.0f, Context);
	if (!SpecHandle.IsValid()) {
		return;
	}
	//3.Set Values and Tag
	static const FGameplayTag DamageTag =FGameplayTag::RequestGameplayTag(FName(TEXT("Data.Damage")));
	SpecHandle.Data->SetSetByCallerMagnitude(DamageTag, DamageAmount);
	//4.Apply Effect
	SourceASC->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), TargetASC);

	UE_LOG(LogTPSGAME, Log, TEXT("[Combat]Apply Damage: %f"), DamageAmount);
}

