#pragma once

#include "CoreMinimal.h"
#include "TowerDataAsset.h"
#include "SlotTowerDataAsset.generated.h"

UCLASS(BlueprintType)
class TOWERDEFENSE_API USlotTowerDataAsset : public UTowerDataAsset
{
    GENERATED_BODY()

public:
    //proba en %
    
    //triplet lvl 1
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Machine à Sous|Proba", meta = (ClampMin = "0.0", ClampMax = "100.0"))
    float BaseTripleChance = 5.0f;

    //bonus de chance de Triplet au lvl UP
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Machine à Sous|Proba", meta = (ClampMin = "0.0"))
    float TripleChanceBonusParLevel = 5.0f;

    //chance max du triplet
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Machine à Sous|Proba", meta = (ClampMin = "0.0", ClampMax = "100.0"))
    float MaxTripleChance = 50.0f;

    //chance de base paire lvl 1
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Machine à Sous|Proba", meta = (ClampMin = "0.0", ClampMax = "100.0"))
    float BasePairChance = 25.0f;

    //bonus de chance de Paire au lvlUP
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Machine à Sous|Proba", meta = (ClampMin = "0.0"))
    float PairChanceBonusParLevel = 3.0f;

    //chance maximum paire
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Machine à Sous|Proba", meta = (ClampMin = "0.0", ClampMax = "100.0"))
    float MaxPairChance = 50.0f;

    //Dmg
    
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Machine à Sous|Dégâts")
    float SingleDamageMultiplier = 1.0f; //aucune combinaison

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Machine à Sous|Dégâts")
    float PairDamageMultiplier = 2.0f;   //paire

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Machine à Sous|Dégâts")
    float TripleDamageMultiplier = 4.0f; //triplet

    //assets
    
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Machine à Sous|Projectiles")
    TSubclassOf<class AProjectileBase> StandardProjectileClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Machine à Sous|Projectiles")
    TSubclassOf<class AProjectileBase> PairProjectileClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Machine à Sous|Projectiles")
    TSubclassOf<class AProjectileBase> JackpotProjectileClass;
};