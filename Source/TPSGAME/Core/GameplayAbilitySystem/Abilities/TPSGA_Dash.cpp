#include "Core/GameplayAbilitySystem/Abilities/TPSGA_Dash.h"

#include "Abilities/Tasks/AbilityTask_ApplyRootMotionConstantForce.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/RootMotionSource.h"
#include "GameplayTagContainer.h"
#include "TPSGAME.h"
#include "TPSGAMECharacter.h"
#include "NiagaraSystem.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

UTPSGA_Dash::UTPSGA_Dash()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;

	FGameplayTagContainer Tags;
	Tags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.Movement.Dash"), false));
	SetAssetTags(Tags);
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> Lightning(TEXT("/Game/Gameplay/VFX/Dash/NS_DashLightning.NS_DashLightning"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Echo(TEXT("/Game/Gameplay/VFX/Dash/M_DashEcho.M_DashEcho"));
	DashLightning = Lightning.Object;
	EchoMaterial = Echo.Object;
}

void UTPSGA_Dash::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	// CommitAbility 
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		UE_LOG(LogTPSGAME, Log, TEXT("[GA_Dash] commit failed (cooldown or blocked)"));
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	AActor* Avatar = GetAvatarActorFromActorInfo();
	if (!Avatar)
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[GA_Dash] no avatar actor"));
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	DashTask = UAbilityTask_ApplyRootMotionConstantForce::ApplyRootMotionConstantForce(
		this,
		NAME_None,
		ComputeDashDirection(Avatar),
		DashStrength,
		DashDuration,
		false,                                                          // bIsAdditive
		nullptr,                                                        // StrengthOverTime
		ERootMotionFinishVelocityMode::MaintainLastRootMotionVelocity,  // 结束时保留速度，能接上跑动
		FVector::ZeroVector,                                            // SetVelocityOnFinish
		0.f,                                                            // ClampVelocityOnFinish
		bEnableGravityDuringDash);

	if (!DashTask)
	{
		UE_LOG(LogTPSGAME, Warning, TEXT("[GA_Dash] failed to create root motion task"));
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}
	 
	DashTask->OnFinish.AddDynamic(this, &UTPSGA_Dash::OnDashFinished);
	if (ATPSGAMECharacter* Character = Cast<ATPSGAMECharacter>(Avatar))
	{
		Character->SetDashTrail(GetClass());
	}
	DashTask->ReadyForActivation();

	UE_LOG(LogTPSGAME, Log, TEXT("[GA_Dash] activate strength=%.0f duration=%.2f authority=%d"),
		DashStrength, DashDuration, ActorInfo && ActorInfo->IsNetAuthority() ? 1 : 0);
}

void UTPSGA_Dash::OnDashFinished()
{
	// 任务完成后会自己销毁，这里只清指针，避免 EndAbility 里重复 EndTask
	DashTask = nullptr;

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

void UTPSGA_Dash::EndAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility,
	bool bWasCancelled)
{
	// 被打断（例如死亡、被控）时任务还在跑，必须手动结束，否则 Root Motion 会一直施力
	if (DashTask)
	{
		DashTask->EndTask();
		DashTask = nullptr;
	}

	if (ATPSGAMECharacter* Character = ActorInfo ? Cast<ATPSGAMECharacter>(ActorInfo->AvatarActor.Get()) : nullptr)
	{
		Character->SetDashTrail(nullptr);
	}
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

FVector UTPSGA_Dash::ComputeDashDirection(const AActor* Avatar) const
{
	if (!Avatar)
	{
		return FVector::ForwardVector;
	}

	if (bUseActorForward)
	{
		return Avatar->GetActorForwardVector().GetSafeNormal();
	}

	// 沿镜头朝向：只取 Yaw，避免往天上冲
	if (const APawn* Pawn = Cast<APawn>(Avatar))
	{
		if (const AController* Controller = Pawn->GetController())
		{
			const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
			return YawRotation.Vector().GetSafeNormal();
		}
	}

	return Avatar->GetActorForwardVector().GetSafeNormal();
}
