#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "../dataAssets/WaveDataAsset.h"
#include "WaveManager.generated.h"

class AEnemySpawner;
class AEnemyBase;
class USoundBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnWaveStateChanged, int32, CurrentWaveNumber, const FText&, WaveTitle);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnIntermissionTimerTick, float, RemainingSeconds);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAllWavesCleared);

UCLASS()
class TOWERDEFENSE_API AWaveManager : public AActor
{
    GENERATED_BODY()

public:
    AWaveManager();

    UFUNCTION(BlueprintCallable, Category = "Vagues")
    void PasserIntervague();

    UFUNCTION(BlueprintCallable, Category = "Vagues")
    void LancerVague();

    // Événements pour le HUD
    UPROPERTY(BlueprintAssignable, Category = "Vagues|Événements")
    FOnWaveStateChanged OnWaveStarted;

    UPROPERTY(BlueprintAssignable, Category = "Vagues|Événements")
    FOnWaveStateChanged OnWaveEnded;

    UPROPERTY(BlueprintAssignable, Category = "Vagues|Événements")
    FOnIntermissionTimerTick OnIntermissionTick;

    UPROPERTY(BlueprintAssignable, Category = "Vagues|Événements")
    FOnAllWavesCleared OnAllWavesCleared;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditInstanceOnly, Category = "Configuration")
    TObjectPtr<UDataTable> WaveDataTable;

    UPROPERTY(EditInstanceOnly, Category = "Configuration")
    TObjectPtr<AActor> GoalActor;

    //Spawner 0 (Gauche), Spawner 1 (Haut-Gauche), Spawner 2 (Haut-Droite)
    UPROPERTY(EditInstanceOnly, Category = "Configuration")
    TArray<TObjectPtr<AEnemySpawner>> Spawners;
    
    //sons
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vagues|Audio")
    TObjectPtr<USoundBase> SoundDebutVague;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Vagues|Audio")
    TObjectPtr<USoundBase> SoundFinVague;

private:
    int32 CurrentWaveIndex = 0;
    int32 CurrentSpawnStepIndex = 0;
    int32 ActiveEnemiesCount = 0;
    bool bWaveInProgress = false;
    
    TArray<FWaveConfig*> VaguesList;

    float RemainingIntermissionTime = 0.0f;

    FTimerHandle SpawnTimerHandle;
    FTimerHandle IntermissionTimerHandle;

    void TraiterProchainSpawn();
    void DemarrerIntervague(float Duree);
    void TickIntervague();
    void VerifierFinDeVague();

    UFUNCTION()
    void OnEnemyElimine(AEnemyBase* Enemy);

    UFUNCTION()
    void OnEnemyAtteintGoal(AEnemyBase* Enemy, int32 Damage);
};