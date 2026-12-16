#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemySpawner.generated.h"

class AEnemyBase;
class UBoxComponent;

UCLASS()
class TOWERDEFENSE_API AEnemySpawner : public AActor
{
    GENERATED_BODY()

public:
    AEnemySpawner();
    AEnemyBase* SpawnMonstre(TSubclassOf<AEnemyBase> EnemyClass, AActor* GoalActor);

protected:
    //zone de spawn
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Composants")
    TObjectPtr<UBoxComponent> SpawnArea;

    FVector ObtenirPositionSpawnAleatoire() const;
};