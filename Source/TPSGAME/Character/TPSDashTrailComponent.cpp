#include "Character/TPSDashTrailComponent.h"

#include "Components/PoseableMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Core/GameplayAbilitySystem/Abilities/TPSGA_Dash.h"
#include "GameFramework/Character.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"

UTPSDashTrailComponent::UTPSDashTrailComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	PrimaryComponentTick.TickGroup = TG_PostPhysics;
}

void UTPSDashTrailComponent::SetEffect(TSubclassOf<UTPSGA_Dash> AbilityClass)
{
	ActiveEffect = AbilityClass;
	if (ActiveEffect)
	{
		// Bound the effect even if a remote client misses the stop message.
		Remaining = ActiveEffect.GetDefaultObject()->DashDuration;
		CapturePose();
		SetComponentTickEnabled(true);
	}
}

void UTPSDashTrailComponent::CapturePose()
{
	ACharacter* Character = Cast<ACharacter>(GetOwner());
	USkeletalMeshComponent* Source = Character ? Character->GetMesh() : nullptr;
	if (!Source || !Source->GetSkinnedAsset())
	{
		return;
	}

	LastPosition = Character->GetActorLocation();
	const UTPSGA_Dash* FX = ActiveEffect.GetDefaultObject();
	if (FX->DashLightning)
	{
		const FVector Center = LastPosition + FVector::UpVector * 12.f;
		const FVector Offset = Character->GetActorRightVector() * 23.f + FVector::UpVector * 27.f;
		for (float Side : {-1.f, 1.f})
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, FX->DashLightning,
				Center + Side * Offset, Character->GetActorRotation());
		}
	}
	if (!FX->EchoMaterial || FX->EchoBrightness <= 0.f)
	{
		return;
	}

	// Keep the pose in world space, independent of subsequent character movement.
	UPoseableMeshComponent* Pose = NewObject<UPoseableMeshComponent>(Character);
	Pose->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Pose->SetGenerateOverlapEvents(false);
	Pose->SetCanEverAffectNavigation(false);
	Pose->SetCastShadow(false);
	Pose->SetSkinnedAssetAndUpdate(Source->GetSkinnedAsset());
	Pose->SetWorldTransform(Source->GetComponentTransform());
	UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(FX->EchoMaterial, Pose);
	Material->SetScalarParameterValue(TEXT("EchoFade"), FX->EchoBrightness);
	for (int32 Slot = 0; Slot < Source->GetNumMaterials(); ++Slot)
	{
		Pose->SetMaterial(Slot, Material);
	}
	Pose->RegisterComponent();
	Pose->CopyPoseFromSkeletalComponent(Source);
	Echoes.Add(FEcho{Pose, Material, 0.f, FX->EchoLifetime, FX->EchoBrightness});
}

void UTPSDashTrailComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* TickFunction)
{
	Super::TickComponent(DeltaTime, TickType, TickFunction);
	for (int32 Index = Echoes.Num() - 1; Index >= 0; --Index)
	{
		FEcho& Echo = Echoes[Index];
		Echo.Age += DeltaTime;
		if (Echo.Age >= Echo.Lifetime || !Echo.Material.IsValid() || !Echo.Pose.IsValid())
		{
			if (Echo.Pose.IsValid())
			{
				Echo.Pose->DestroyComponent();
			}
			Echoes.RemoveAtSwap(Index);
			continue;
		}
		const float Fade = 1.f - Echo.Age / Echo.Lifetime;
		Echo.Material->SetScalarParameterValue(TEXT("EchoFade"), Echo.Brightness * Fade * Fade);
	}

	if (ActiveEffect)
	{
		Remaining -= DeltaTime;
		if (Remaining <= 0.f)
		{
			ActiveEffect = nullptr;
		}
		else if (FVector::DistSquared(LastPosition, GetOwner()->GetActorLocation()) >=
			FMath::Square(ActiveEffect.GetDefaultObject()->EchoSpacing))
		{
			CapturePose();
		}
	}
	SetComponentTickEnabled(ActiveEffect != nullptr || !Echoes.IsEmpty());
}
