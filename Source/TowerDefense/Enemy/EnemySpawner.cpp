#include "EnemySpawner.h"
#include "EnemyBase.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetMathLibrary.h"

AEnemySpawner::AEnemySpawner()
{
    PrimaryActorTick.bCanEverTick = false;

    SpawnArea = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnArea"));
    RootComponent = SpawnArea;
    SpawnArea->InitBoxExtent(FVector(100.0f, 100.0f, 20.0f));
    SpawnArea->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

FVector AEnemySpawner::ObtenirPositionSpawnAleatoire() const
{
    const FVector Extents = SpawnArea->GetScaledBoxExtent();

    const float RandomX = FMath::RandRange(-Extents.X, Extents.X);
    const float RandomY = FMath::RandRange(-Extents.Y, Extents.Y);
    const FVector LocalPoint(RandomX, RandomY, 0.0f);

    return SpawnArea->GetComponentTransform().TransformPosition(LocalPoint);
}

AEnemyBase* AEnemySpawner::SpawnMonstre(TSubclassOf<AEnemyBase> EnemyClass, AActor* GoalActor)
{
    if (!EnemyClass || !GetWorld()) return nullptr;

    //random position
    const FVector SpawnLoc = ObtenirPositionSpawnAleatoire();
    const FRotator SpawnRot = SpawnArea->GetComponentRotation();
    const FTransform SpawnTransform(SpawnRot, SpawnLoc);

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    AEnemyBase* NewEnemy = GetWorld()->SpawnActor<AEnemyBase>(EnemyClass, SpawnTransform, Params);
    if (NewEnemy)
    {
        NewEnemy->SpawnDefaultController();
        NewEnemy->LancerVersObjectif(GoalActor);
    }
    return NewEnemy;
}