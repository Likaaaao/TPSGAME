#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "TPSGA_Dash.generated.h"

class UAbilityTask_ApplyRootMotionConstantForce;
class UNiagaraSystem;
class UMaterialInterface;

/**
 * Gameplay Ability Dash
 */
UCLASS()
class TPSGAME_API UTPSGA_Dash : public UGameplayAbility
{
	GENERATED_BODY()

public:

	UTPSGA_Dash();

	/** World-space electrical burst at each captured pose. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Dash|VFX")
	TObjectPtr<UNiagaraSystem> DashLightning;

	/** Additive silhouette material with an EchoFade scalar. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Dash|VFX")
	TObjectPtr<UMaterialInterface> EchoMaterial;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Dash|VFX", meta=(ClampMin="25", Units="cm"))
	float EchoSpacing = 85.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Dash|VFX", meta=(ClampMin="0.05", ClampMax="1", Units="s"))
	float EchoLifetime = 0.19f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Dash|VFX", meta=(ClampMin="0", ClampMax="4"))
	float EchoBrightness = 0.85f;

	/** 施力大小（cm/s）。理论位移 : DashStrength × DashDuration */
	UPROPERTY(EditDefaultsOnly, Category = "Dash")
	float DashStrength = 2000.f;

	/** 施力时长（秒） */
	UPROPERTY(EditDefaultsOnly, Category = "Dash")
	float DashDuration = 0.25f;

	/** 冲刺期间是否受重力影响（false = 空中也能水平冲） */
	UPROPERTY(EditDefaultsOnly, Category = "Dash")
	bool bEnableGravityDuringDash = false;

	/** true = 沿角色朝向；false = 沿镜头朝向（水平投影） */
	UPROPERTY(EditDefaultsOnly, Category = "Dash")
	bool bUseActorForward = true;

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool bReplicateEndAbility,
		bool bWasCancelled) override;

protected:

	/** 任务播放完毕的回调（绑定到 AbilityTask 的 OnFinish） */
	UFUNCTION()
	void OnDashFinished();

	/** 计算冲刺方向（单位向量） */
	FVector ComputeDashDirection(const AActor* Avatar) const;

	/** 当前运行的冲刺任务；EndAbility 时清空 */
	UPROPERTY(Transient)
	TObjectPtr<UAbilityTask_ApplyRootMotionConstantForce> DashTask;
};
