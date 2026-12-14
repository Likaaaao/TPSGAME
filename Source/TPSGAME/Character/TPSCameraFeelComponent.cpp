#include "Character/TPSCameraFeelComponent.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/SpringArmComponent.h"

UTPSCameraFeelComponent::UTPSCameraFeelComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
}

void UTPSCameraFeelComponent::BeginPlay()
{
	Super::BeginPlay();

	ResolveTargets();

	CurrentFOV = BaseFOV;
	if (ResolvedCamera)
	{
		ResolvedCamera->SetFieldOfView(CurrentFOV);

		// get base camera location and rotation
		BaseCameraLocation = ResolvedCamera->GetRelativeLocation();
		BaseCameraRotation = ResolvedCamera->GetRelativeRotation();
	}
}

void UTPSCameraFeelComponent::SetMoveInputRight(float InRight)
{
	MoveInputRight = FMath::Clamp(InRight, -1.f, 1.f);
}

void UTPSCameraFeelComponent::SetExternalFOVBonus(float InBonus, bool bAdditive)
{
	ExternalFOVBonus = bAdditive ? ExternalFOVBonus + InBonus : InBonus;
}

bool UTPSCameraFeelComponent::ResolveTargets()
{
	if (!ResolvedBoom)
	{
		ResolvedBoom = CameraBoom;
		if (!ResolvedBoom)
		{
			if (const AActor* Owner = GetOwner())
			{
				ResolvedBoom = Owner->FindComponentByClass<USpringArmComponent>();
			}
		}
	}

	if (!ResolvedCamera)
	{
		ResolvedCamera = FollowCamera;
		if (!ResolvedCamera)
		{
			if (const AActor* Owner = GetOwner())
			{
				ResolvedCamera = Owner->FindComponentByClass<UCameraComponent>();
			}
		}
	}

	return ResolvedBoom && ResolvedCamera;
}

void UTPSCameraFeelComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateCamera(DeltaTime);
}

void UTPSCameraFeelComponent::UpdateCamera(float DeltaTime)
{
	if (!ResolveTargets())
	{
		return;
	}

	// 相机只在本机有意义：服务器上为远程玩家跑它属于纯浪费，模拟代理同理。
	const APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!OwnerPawn || !OwnerPawn->IsLocallyControlled())
	{
		return;
	}

	const float RefSpeed = FMath::Max(ReferenceSpeed, 1.f);

	// 只取水平速度：下落不应该把 FOV 拉宽。
	const FVector Velocity = OwnerPawn->GetVelocity();
	const float Speed2D = Velocity.Size2D();
	const float SpeedRatio = FMath::Clamp(Speed2D / RefSpeed, 0.f, 1.f);

	// 1) FOV = 基础 + 速度加成 + 技能追加
	const float TargetFOV = BaseFOV + MaxSpeedFOVBonus * SpeedRatio + ExternalFOVBonus;
	CurrentFOV = FMath::FInterpTo(CurrentFOV, TargetFOV, DeltaTime, CameraInterpSpeed);
	ResolvedCamera->SetFieldOfView(CurrentFOV);

	// 2) 相机臂偏移：随速度后拉，随 A/D 输入侧倾。
	//    侧倾不用速度算：角色会转向移动方向，横向速度分量几乎为 0。
	float TargetOffsetX = 0.f;
	float TargetOffsetY = 0.f;

	if (Speed2D > 1.f)
	{
		TargetOffsetX = ForwardOffsetScale * SpeedRatio;
		TargetOffsetY = StrafeOffsetScale * MoveInputRight;
	}

	ResolvedBoom->SocketOffset.X = FMath::FInterpTo(ResolvedBoom->SocketOffset.X, TargetOffsetX, DeltaTime, CameraInterpSpeed);
	ResolvedBoom->SocketOffset.Y = FMath::FInterpTo(ResolvedBoom->SocketOffset.Y, TargetOffsetY, DeltaTime, CameraInterpSpeed);

	// 3) 测试用的速度抖动
	ApplySpeedShake(SpeedRatio);
}

/**
 * 速度越快，相机噪声偏移越大；静止时完全不动。
 * 无成员状态：相位取自 GetWorld()->GetTimeSeconds()。
 * 正式方案应改成 UCameraShakeBase 资产，由 PlayerCameraManager 管理生命周期。
 */
void UTPSCameraFeelComponent::ApplySpeedShake(float SpeedRatio)
{
	if (!ResolvedCamera)
	{
		return;
	}

	if (ShakePositionAmplitude <= 0.f && ShakeRollDegrees <= 0.f)
	{
		return;
	}

	const UWorld* World = GetWorld();
	const float Time = World ? World->GetTimeSeconds() : 0.f;

	// 平方：走路几乎察觉不到，冲刺才明显
	const float Amplitude = SpeedRatio * SpeedRatio;
	const float Phase = Time * ShakeFrequency;

	// 三条互不相关的噪声通道：横向、垂直、Roll
	const float NoiseY = FMath::PerlinNoise1D(Phase);
	const float NoiseZ = FMath::PerlinNoise1D(Phase + 37.3f);
	const float NoiseRoll = FMath::PerlinNoise1D(Phase + 71.9f);

	ResolvedCamera->SetRelativeLocation(BaseCameraLocation + FVector(
		0.f,
		NoiseY * ShakePositionAmplitude * Amplitude,
		NoiseZ * ShakePositionAmplitude * Amplitude));

	ResolvedCamera->SetRelativeRotation(BaseCameraRotation + FRotator(
		0.f,
		0.f,
		NoiseRoll * ShakeRollDegrees * Amplitude));
}
