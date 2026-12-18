// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/NotifyStates/TPSANS_AttackWindow.h"
#include "Components/SkeletalMeshComponent.h"
#include "TPSGAME/TPSGAMECharacter.h"
#include "Core/Weapon/CombatComponent.h"
#include "TPSGAME.h"

void UTPSANS_AttackWindow::NotifyBegin(
	USkeletalMeshComponent* MeshComp, 
	UAnimSequenceBase* Animation, 
	float TotalDuration, 
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	UCombatComponent* Combat = GetCombatComponent(MeshComp);
	if (!IsValid(Combat)) {
		return;
	}
	Combat->AttackHitDetectionStarted();

}

void UTPSANS_AttackWindow::NotifyEnd(
	USkeletalMeshComponent* MeshComp, 
	UAnimSequenceBase* Animation, 
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	UCombatComponent* Combat = GetCombatComponent(MeshComp);
	if (!IsValid(Combat)) {
		return;
	}

	Combat->AttackHitDetectionEnded();

}

void UTPSANS_AttackWindow::NotifyTick(
	USkeletalMeshComponent* MeshComp,
	UAnimSequenceBase* Animation,
	float FrameDeltaTime,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	UCombatComponent* Combat = GetCombatComponent(MeshComp);
	if (!IsValid(Combat)) {
		return;
	}
	Combat->AttackHitDetection();

}

UCombatComponent* UTPSANS_AttackWindow::GetCombatComponent(USkeletalMeshComponent* MeshComp) const
{
	if (!MeshComp) {
		return nullptr;
	}
	AActor* Owner = MeshComp->GetOwner();
	if (!Owner) {
		return nullptr;
	}
	ATPSGAMECharacter* Character = Cast<ATPSGAMECharacter>(MeshComp->GetOwner());
	if (!Character) {
		return nullptr;
	}
	UCombatComponent* Combat = Character->GetCombatComponent();
	if (!IsValid(Combat)) {
		return nullptr;
	}
	return Combat;
}
