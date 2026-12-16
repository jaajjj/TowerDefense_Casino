#include "WaveManager.h"

#include "GameMode_TD.h"
#include "../Enemy/EnemyBase.h"
#include "../Enemy/EnemySpawner.h"
#include "Kismet/GameplayStatics.h"

AWaveManager::AWaveManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AWaveManager::BeginPlay()
{
    Super::BeginPlay();
    
    if (WaveDataTable)
    {
        WaveDataTable->GetAllRows<FWaveConfig>(TEXT("WaveManager Init"), VaguesList);
    }

    //delay de 3s avant début
    DemarrerIntervague(3.0f);
}

void AWaveManager::DemarrerIntervague(float Duree)
{
    bWaveInProgress = false;
    RemainingIntermissionTime = Duree;

    GetWorldTimerManager().ClearTimer(IntermissionTimerHandle);
    GetWorldTimerManager().SetTimer(IntermissionTimerHandle, this, &AWaveManager::TickIntervague, 1.0f, true);
}

void AWaveManager::TickIntervague()
{
    RemainingIntermissionTime -= 1.0f;
    OnIntermissionTick.Broadcast(FMath::Max(0.0f, RemainingIntermissionTime));

    if (RemainingIntermissionTime <= 0.0f)
    {
        GetWorldTimerManager().ClearTimer(IntermissionTimerHandle);
        LancerVague();
    }
}

void AWaveManager::PasserIntervague()
{
    if (bWaveInProgress) return;

    GetWorldTimerManager().ClearTimer(IntermissionTimerHandle);
    RemainingIntermissionTime = 0.0f;
    OnIntermissionTick.Broadcast(0.0f);
    LancerVague();
}

void AWaveManager::LancerVague()
{
    if (AGameMode_TD* GM = Cast<AGameMode_TD>(UGameplayStatics::GetGameMode(GetWorld())))
    {
        GM->DefinirVagueActuelle(CurrentWaveIndex + 1);
    }

    bWaveInProgress = true;
    CurrentSpawnStepIndex = 0;
    ActiveEnemiesCount = 0;

    FText TitreActuel = FText::GetEmpty();
    if (VaguesList.IsValidIndex(CurrentWaveIndex))
    {
        TitreActuel = VaguesList[CurrentWaveIndex]->WaveTitle;
    }
    
    OnWaveStarted.Broadcast(CurrentWaveIndex + 1, TitreActuel);
    if (SoundDebutVague)
    {
        UGameplayStatics::PlaySound2D(this, SoundDebutVague);
    }
    TraiterProchainSpawn();
}

void AWaveManager::TraiterProchainSpawn()
{
    if (!VaguesList.IsValidIndex(CurrentWaveIndex)) return;

    FWaveConfig WaveActuelle = *VaguesList[CurrentWaveIndex];

    if (!WaveActuelle.SpawnSequence.IsValidIndex(CurrentSpawnStepIndex))
    {
        return;
    }

    const FEnemySpawnStep& Step = WaveActuelle.SpawnSequence[CurrentSpawnStepIndex];

    if (Spawners.IsValidIndex(Step.SpawnerIndex) && IsValid(Spawners[Step.SpawnerIndex]))
    {
        AEnemyBase* Spawned = Spawners[Step.SpawnerIndex]->SpawnMonstre(Step.EnemyClass, GoalActor);
        if (Spawned)
        {
            ActiveEnemiesCount++;
            Spawned->OnEnemyDeath.AddDynamic(this, &AWaveManager::OnEnemyElimine);
            Spawned->OnEnemyReachedGoal.AddDynamic(this, &AWaveManager::OnEnemyAtteintGoal);
        }
    }
    CurrentSpawnStepIndex++;

    if (WaveActuelle.SpawnSequence.IsValidIndex(CurrentSpawnStepIndex))
    {
        const float NextDelay = WaveActuelle.SpawnSequence[CurrentSpawnStepIndex].DelayBeforeSpawn;
        GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &AWaveManager::TraiterProchainSpawn, NextDelay, false);
    }
    else
    {
        VerifierFinDeVague();
    }
}

void AWaveManager::OnEnemyElimine(AEnemyBase* Enemy)
{
    ActiveEnemiesCount--;
    
    if (AGameMode_TD* GM = Cast<AGameMode_TD>(UGameplayStatics::GetGameMode(GetWorld())))
    {
        GM->AjouterJetons(Enemy->GetGoldReward());
    }

    VerifierFinDeVague();
}

void AWaveManager::OnEnemyAtteintGoal(AEnemyBase* Enemy, int32 Damage)
{
    if (AGameMode_TD* GM = Cast<AGameMode_TD>(UGameplayStatics::GetGameMode(GetWorld())))
    {
        GM->InfligerDegatsAuCasino(Damage);
    }
    
    ActiveEnemiesCount--;
    VerifierFinDeVague();
}

void AWaveManager::VerifierFinDeVague()
{
    if (!VaguesList.IsValidIndex(CurrentWaveIndex)) return;

    FWaveConfig WaveActuelle = *VaguesList[CurrentWaveIndex];

    const bool bTousSpawnes = (CurrentSpawnStepIndex >= WaveActuelle.SpawnSequence.Num());

    if (bTousSpawnes && ActiveEnemiesCount <= 0)
    {
        //tous les enemy sont morts
        OnWaveEnded.Broadcast(CurrentWaveIndex + 1, WaveActuelle.WaveTitle);
        if (SoundFinVague)
        {
            UGameplayStatics::PlaySound2D(this, SoundFinVague);
        }
        CurrentWaveIndex++;

        if (VaguesList.IsValidIndex(CurrentWaveIndex))
        {
            DemarrerIntervague(WaveActuelle.IntermissionDuration);
        }
        else
        {
            if (AGameMode_TD* GM = Cast<AGameMode_TD>(UGameplayStatics::GetGameMode(GetWorld())))
            {
                GM->DeclencherFinDePartie(true);
            }
            OnAllWavesCleared.Broadcast();
        }
    }
}