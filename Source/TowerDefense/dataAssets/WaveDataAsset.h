#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "WaveDataAsset.generated.h"

class AEnemyBase;

USTRUCT(BlueprintType)
struct FEnemySpawnStep
{
	GENERATED_BODY()

	//0: Gauche, 1: Haut-Gauche, 2: Haut-Droite
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn", meta = (ClampMin = "0", ClampMax = "2"))
	int32 SpawnerIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn")
	TSubclassOf<AEnemyBase> EnemyClass;

	//dely avant spawn
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn", meta = (ClampMin = "0.05"))
	float DelayBeforeSpawn = 1.0f;
};

USTRUCT(BlueprintType)
struct FWaveConfig : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vague")
	FText WaveTitle;

	//spawn monstre
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vague")
	TArray<FEnemySpawnStep> SpawnSequence;

	//temps avant prochaine vague
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vague", meta = (ClampMin = "0.0"))
	float IntermissionDuration = 10.0f;
};