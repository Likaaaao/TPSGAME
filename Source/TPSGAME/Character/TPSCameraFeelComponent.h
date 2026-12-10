#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TPSCameraFeelComponent.generated.h"

class USpringArmComponent;
class UCameraComponent;

/**
 * Camera Feel Component
 */
UCLASS(ClassGroup = (TPS), meta = (BlueprintSpawnableComponent))
class TPSGAME_API UTPSCameraFeelComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UTPSCameraFeelComponent();

	virtual void BeginPlay() override;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;

	/** -1..1 的左右移动输入（A = -1，D = +1），由角色在 DoMove 里写入。 */
	UFUNCTION(BlueprintCallable, Category = "Camera|Feel")
	void SetMoveInputRight(float InRight);

	/** 技能追加的 FOV（冲刺 / 瞄准）。bAdditive = false 表示覆盖。 */
	UFUNCTION(BlueprintCallable, Category = "Camera|Feel")
	void SetExternalFOVBonus(float InBonus, bool bAdditive = false);

	// ---------------- 目标组件 ----------------

	/** 相机臂；留空则自动查找 Owner 上的 USpringArmComponent */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Feel")
	TObjectPtr<USpringArmComponent> CameraBoom;

	/** 相机；留空则自动查找 Owner 上的 UCameraComponent */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Feel")
	TObjectPtr<UCameraComponent> FollowCamera;

	// ---------------- FOV / 偏移 ----------------

	/** 静止时的 FOV */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Feel")
	float BaseFOV = 90.f;

	/** 满速（ReferenceSpeed）时额外增加的 FOV */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Feel")
	float MaxSpeedFOVBonus = 12.f;

	/** 满速时相机向后拉的距离（SocketOffset.X） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Feel")
	float ForwardOffsetScale = 20.f;

	/** 满速侧移时相机横向偏移（SocketOffset.Y） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Feel")
	float StrafeOffsetScale = 35.f;

	/** FOV / 偏移的插值速度（越大越跟手） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Feel")
	float CameraInterpSpeed = 4.f;

	/** 归一化用的参考速度，一般填冲刺速度 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Feel")
	float ReferenceSpeed = 600.f;

	// ---------------- 测试用的速度抖动 ----------------

	/** 满速时的位置抖动幅度（单位）；0 表示关闭 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Shake")
	float ShakePositionAmplitude = 1.5f;

	/** 满速时的镜头翻滚幅度（度） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Shake")
	float ShakeRollDegrees = 0.15f;

	/** 抖动噪声频率（越大越急） */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera|Shake")
	float ShakeFrequency = 3.f;

private:

	/** 解析并缓存目标组件，找不到返回 false。 */
	bool ResolveTargets();

	void UpdateCamera(float DeltaTime);

	/**
	 * ==== 测试用，不是最终方案 ====
	 * 速度越快噪声偏移越大，静止时完全不动。无成员状态，相位取世界时间。
	 * 正式方案应改成 UCameraShakeBase 资产，交给 PlayerCameraManager。
	 */
	void ApplyTestSpeedShake(float SpeedRatio);

	UPROPERTY(Transient)
	TObjectPtr<USpringArmComponent> ResolvedBoom;

	UPROPERTY(Transient)
	TObjectPtr<UCameraComponent> ResolvedCamera;

	/** 上一帧写入相机的 FOV，作为插值起点 */
	float CurrentFOV = 90.f;

	/** 相机在蓝图里摆好的相对位置/旋转；抖动写的是「这个基准 + 噪声」，否则会覆盖手工偏移 */
	FVector BaseCameraLocation = FVector::ZeroVector;
	FRotator BaseCameraRotation = FRotator::ZeroRotator;

	/** 当前左右输入（-1..1） */
	float MoveInputRight = 0.f;

	/** 技能追加的 FOV */
	float ExternalFOVBonus = 0.f;
};
