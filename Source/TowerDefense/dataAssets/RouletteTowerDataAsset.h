#pragma once

#include "CoreMinimal.h"
#include "TowerDataAsset.h"
#include "RouletteTowerDataAsset.generated.h"

UCLASS(BlueprintType)
class TOWERDEFENSE_API URouletteTowerDataAsset : public UTowerDataAsset
{
	GENERATED_BODY()

public:
	//chance base
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Roulette|Proba", meta = (ClampMin = "0.0", ClampMax = "100.0"))
	float BaseGreenChance = 5.0f;

	//bonus level chance
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Roulette|Proba", meta = (ClampMin = "0.0"))
	float GreenChanceBonusParLevel = 5.0f;

	//max chance
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Roulette|Proba", meta = (ClampMin = "0.0", ClampMax = "100.0"))
	float MaxGreenChance = 35.0f;
	
	//splash
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roulette")
	float SplashRadius = 250.0f;
};