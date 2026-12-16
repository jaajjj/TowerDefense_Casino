#include "TowerSlot.h"
#include "TowerDefense/dataAssets/SlotTowerDataAsset.h"
#include "../Projectile/ProjectileBase.h"
#include "Kismet/GameplayStatics.h"


ATowerSlot::ATowerSlot()
{
    MuzzleLocation = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzleLocation"));
    MuzzleLocation->SetupAttachment(RootComponent);
}
//return le résult du tirage (rien, pair ou triplet)
ESlotOutcome ATowerSlot::CalculerTirage(int32& OutSymb1, int32& OutSymb2, int32& OutSymb3) const
{
//data
    const USlotTowerDataAsset* SlotData = Cast<USlotTowerDataAsset>(TowerData);
    float ChanceTriple = 5.0f;
    float ChancePaire = 25.0f;

    if (SlotData)
    {
        const int32 levelAvant = CurrentLevel - 1;
        ChanceTriple = FMath::Clamp(SlotData->BaseTripleChance + (levelAvant * SlotData->TripleChanceBonusParLevel), 0.0f, SlotData->MaxTripleChance);
        ChancePaire = FMath::Clamp(SlotData->BasePairChance + (levelAvant * SlotData->PairChanceBonusParLevel), 0.0f, SlotData->MaxPairChance);
    }

    const float Roll = FMath::FRandRange(0.0f, 100.0f);

    //TRIPLET
    if (Roll < ChanceTriple)
    {
        OutSymb1 = OutSymb2 = OutSymb3 = FMath::RandRange(1, 3);
        return ESlotOutcome::Triple;
    }

    //PAIRE
    if (Roll < (ChanceTriple + ChancePaire))
    {
        const int32 SymbPaire = FMath::RandRange(1, 3);
        const int32 SymbIntrus = (SymbPaire % 3) + 1; // Toujours différent de SymbPaire

        const int32 PositionIntrus = FMath::RandRange(1, 3);
        OutSymb1 = (PositionIntrus == 1) ? SymbIntrus : SymbPaire;
        OutSymb2 = (PositionIntrus == 2) ? SymbIntrus : SymbPaire;
        OutSymb3 = (PositionIntrus == 3) ? SymbIntrus : SymbPaire;
        return ESlotOutcome::Pair;
    }

    //RIEN
    TArray<int32> Symboles = {1, 2, 3};
    for (int32 i = Symboles.Num() - 1; i > 0; i--)
    {
        const int32 j = FMath::RandRange(0, i);
        Symboles.Swap(i, j);
    }

    OutSymb1 = Symboles[0];
    OutSymb2 = Symboles[1];
    OutSymb3 = Symboles[2];
    return ESlotOutcome::Single;
}
void ATowerSlot::ExecuterAttaque()
{
    if (!IsValid(CurrentTarget) || GetDistanceTo(CurrentTarget) > CurrentRange)
    {
        CurrentTarget = ChercherCible();
    }
    if (!IsValid(CurrentTarget))
    {
        return;
    }
    
    CibleEnAttente = CurrentTarget;

    //load du data
    const USlotTowerDataAsset* SlotData = Cast<USlotTowerDataAsset>(TowerData);
    if (!SlotData) return;

    int32 Slot1 = 0, Slot2 = 0, Slot3 = 0;
    const ESlotOutcome Resultat = CalculerTirage(Slot1, Slot2, Slot3);

    //projectile & dmg
    ProjectileClassEnAttente = SlotData->StandardProjectileClass;
    float Multiplicateur = SlotData->SingleDamageMultiplier;

    switch (Resultat)
    {
    //pair
    case ESlotOutcome::Pair:
        ProjectileClassEnAttente = SlotData->PairProjectileClass;
        Multiplicateur = SlotData->PairDamageMultiplier;
        break;
    //triple
    case ESlotOutcome::Triple:
        ProjectileClassEnAttente = SlotData->JackpotProjectileClass;
        Multiplicateur = SlotData->TripleDamageMultiplier;
        break;

    default:
        break;
    }
    DegatsEnAttente = CurrentDamage * Multiplicateur;

    //event broadcast SpinResult
    OnSlotSpinResult.Broadcast(Resultat, Slot1, Slot2, Slot3);
}

void ATowerSlot::TirerProjectileSlot()
{
    if (!IsValid(CibleEnAttente))
    {
        CibleEnAttente = nullptr;
        return;
    }
    
    if (GetDistanceTo(CibleEnAttente) > CurrentRange)
    {
        CibleEnAttente = nullptr;
        return;
    }

    if (!ProjectileClassEnAttente) return;

    UWorld* World = GetWorld();
    if (!World) return;

    const FVector SpawnLoc = MuzzleLocation ? MuzzleLocation->GetComponentLocation() : GetActorLocation();
    const FRotator SpawnRot = (CibleEnAttente->GetActorLocation() - SpawnLoc).Rotation();
    const FTransform SpawnTransform(SpawnRot, SpawnLoc);

    AProjectileBase* Projectile = World->SpawnActorDeferred<AProjectileBase>(
        ProjectileClassEnAttente,
        SpawnTransform,
        this,
        GetInstigator()
    );

    if (Projectile)
    {
        Projectile->Initialiser(DegatsEnAttente, CibleEnAttente);
        Projectile->FinishSpawning(SpawnTransform);
        if (TowerData && TowerData->SoundTir)
        {
            UGameplayStatics::PlaySoundAtLocation(this, TowerData->SoundTir, GetActorLocation());
        }
    }

    //reset la cible
    CibleEnAttente = nullptr;
}

