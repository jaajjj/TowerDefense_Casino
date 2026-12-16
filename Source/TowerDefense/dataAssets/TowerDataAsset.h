#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TowerDataAsset.generated.h"

class USoundBase;

UCLASS(BlueprintType)
class TOWERDEFENSE_API UTowerDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Visuel")
	FText TowerName;

	//Économie
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Économie", meta = (ClampMin = "0"))
	int32 BuyCost = 100;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Économie", meta = (ClampMin = "1.0"))
	float UpgradeCostMultiplier = 1.5f;

	//stats de base (Niveau 1)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat", meta = (ClampMin = "0.0"))
	float BaseDamage = 25.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat", meta = (ClampMin = "0.0"))
	float AttackRange = 800.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat", meta = (ClampMin = "0.05"))
	float AttackCooldown = 1.5f;

	//level up
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Amélioration")
	float DamageMultParLevel = 1.25f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Amélioration")
	float RangeMultParLevel = 1.05f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Amélioration")
	float CooldownMultParLevel = 0.90f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Amélioration")
	int32 MaxLevel = 5;
	
	//sons
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Audio")
	TObjectPtr<USoundBase> SoundTir;
};
