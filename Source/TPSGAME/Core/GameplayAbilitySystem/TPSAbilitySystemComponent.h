// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "TPSAbilitySystemComponent.generated.h"

class UGameplayAbility;
/**
 * 
 */
UCLASS()
class TPSGAME_API UTPSAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "TPSASC|InitAbility")
	TArray<TSubclassOf<UGameplayAbility>> DefaultAbilities;

	UPROPERTY(VisibleInstanceOnly, Category = "TPSASC")
	TArray<FGameplayAbilitySpecHandle> GrantedAbilitiesSpecHandle;

	bool bGranted = false;
	bool bStatsApplied = false;

public:
	UTPSAbilitySystemComponent();

	virtual void InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) override;

	UFUNCTION(BlueprintCallable, Category = "TPSASC")
    void GrantDefaultAbilities();

	UFUNCTION(BlueprintCallable, Category = "TPSASC")
	void ApplyInitStats();

	UFUNCTION(BlueprintCallable, Category = "TPSASC")
	void GrantAbility(TSubclassOf<UGameplayAbility> Ability);

	UFUNCTION(BlueprintCallable, Category = "TPSASC")
	void GrantAbilities(const TArray<TSubclassOf<UGameplayAbility>>& Abilities);

	UFUNCTION(BlueprintCallable, Category = "TPSASC")
	void RemoveAbility(const FGameplayAbilitySpecHandle& Handle);

};
