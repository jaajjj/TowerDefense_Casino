#pragma once

#include "CoreMinimal.h"
#include "TowerDefense/DataAssets/TowerDataAsset.h"
#include "GumballTowerDataAsset.generated.h"

class AProjectileBase;

UCLASS(BlueprintType)
class TOWERDEFENSE_API UGumballTowerDataAsset : public UTowerDataAsset
{
    GENERATED_BODY()

public:
    // Classe du projectile chewing-gum (BP_ProjectileGumBall)
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    TSubclassOf<AProjectileBase> ProjectileClass;
};