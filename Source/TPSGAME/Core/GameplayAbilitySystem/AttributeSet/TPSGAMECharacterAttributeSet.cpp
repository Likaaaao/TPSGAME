#include "Core/GameplayAbilitySystem/AttributeSet/TPSGAMECharacterAttributeSet.h"

#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"
#include "TPSGAME.h"

UTPSGAMECharacterAttributeSet::UTPSGAMECharacterAttributeSet()
{
	InitHealth(100.f);
    InitMaxHealth(100.f);
	InitMoveSpeed(600.f);
	InitIncomingDamage(0.f);
	InitShield(0.f);
}

void UTPSGAMECharacterAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION_NOTIFY(UTPSGAMECharacterAttributeSet, Health, COND_None, REPNOTIFY_Always);
    DOREPLIFETIME_CONDITION_NOTIFY(UTPSGAMECharacterAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UTPSGAMECharacterAttributeSet, MoveSpeed, COND_None, REPNOTIFY_Always);
}

void UTPSGAMECharacterAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetHealthAttribute()) {
		NewValue=FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	if (Attribute == GetMaxHealthAttribute()) {
		NewValue = FMath::Max(0.f, NewValue);
	}
	if (Attribute == GetMoveSpeedAttribute()) {
		NewValue = FMath::Max(0.f, NewValue);
	}
}

void UTPSGAMECharacterAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);

	if (Attribute == GetMaxHealthAttribute()&& GetHealth() > NewValue) {
        SetHealth(NewValue);
	}

}

void UTPSGAMECharacterAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	if (Data.EvaluatedData.Attribute != GetIncomingDamageAttribute())
	{
        return;
	}
	float T_Damage =GetIncomingDamage();
	SetIncomingDamage(0.f);

	if (T_Damage <= 0.f)
	{
		return;
	}

	float T_Shield=GetShield();
	//1:Shield >= Damage
	if (T_Shield >= T_Damage) {
		SetShield(T_Shield - T_Damage);
		return;
	}
	//2:Shield < Damage
    SetShield(0.f);
	float T_Health=GetHealth()-(T_Damage - T_Shield);
    SetHealth(T_Health);
}

void UTPSGAMECharacterAttributeSet::OnRep_Health(const FGameplayAttributeData& OldValue)
{
	UE_LOG(LogTPSGAME, Log, TEXT("[TPS][Attribute] Health %.1f -> %.1f"),
		OldValue.GetCurrentValue(), GetHealth());
}

void UTPSGAMECharacterAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{

}

void UTPSGAMECharacterAttributeSet::OnRep_MoveSpeed(const FGameplayAttributeData& OldValue)
{

}
