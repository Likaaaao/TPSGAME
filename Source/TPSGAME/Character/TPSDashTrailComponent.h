#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TPSDashTrailComponent.generated.h"

class UTPSGA_Dash;
class UPoseableMeshComponent;
class UMaterialInstanceDynamic;

UCLASS()
class UTPSDashTrailComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTPSDashTrailComponent();
	void SetEffect(TSubclassOf<UTPSGA_Dash> AbilityClass);
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* TickFunction) override;

private:
	struct FEcho
	{
		TWeakObjectPtr<UPoseableMeshComponent> Pose;
		TWeakObjectPtr<UMaterialInstanceDynamic> Material;
		float Age;
		float Lifetime;
		float Brightness;
	};
	TArray<FEcho> Echoes;
	UPROPERTY(Transient)
	TSubclassOf<UTPSGA_Dash> ActiveEffect;
	float Remaining = 0.f;
	FVector LastPosition = FVector::ZeroVector;
	void CapturePose();
};
