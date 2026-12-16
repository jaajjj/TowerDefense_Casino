#include "TowerRoulette.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TowerDefense/dataAssets/RouletteTowerDataAsset.h"
#include "NiagaraFunctionLibrary.h"

ATowerRoulette::ATowerRoulette()
{
}

void ATowerRoulette::BeginPlay()
{
    Super::BeginPlay();
    RouletteData = Cast<URouletteTowerDataAsset>(TowerData);
}

ERouletteColor ATowerRoulette::TirerCouleurAleatoire() const
{
    //val def si dataAssets est null
    float ChanceVert = 5.0f; 

    if (RouletteData)
    {
        //Base + (Niveau - 1) * Bonus
        const int32 LevelAvant = CurrentLevel - 1;
        ChanceVert = RouletteData->BaseGreenChance + (LevelAvant * RouletteData->GreenChanceBonusParLevel);
        ChanceVert = FMath::Clamp(ChanceVert, 0.0f, RouletteData->MaxGreenChance);
    }

    //random 0-100
    const float Roll = FMath::FRandRange(0.0f, 100.0f);

    //vert
    if (Roll < ChanceVert)
    {
        return ERouletteColor::Vert;
    }

    //reste du % partagé en 50/50 pour noir et rouge
    const float Reste = 100.0f - ChanceVert;
    const float SeuilRouge = ChanceVert + (Reste / 2.0f);

    //rouge
    if (Roll < SeuilRouge)
    {
        return ERouletteColor::Rouge;
    }
    //noir
    return ERouletteColor::Noir;
}

void ATowerRoulette::ExecuterAttaque()
{

    TArray<AActor*> OverlappingActors;
    RangeCollision->GetOverlappingActors(OverlappingActors);
    bool bEnnemiPresent = false;
    
    //check si ennemy
    for (AActor* Actor : OverlappingActors)
    {
        if (IsValid(Actor) && Actor->ActorHasTag(FName("Enemy")))
        {
            bEnnemiPresent = true;
            break;
        }
    }
    float Multiplicateur = 0.5f;
    //attaque pas si aucun ennemi
    if (!bEnnemiPresent) return;

    const ERouletteColor Resultat = TirerCouleurAleatoire();
    OnRouletteSpin.Broadcast(Resultat);

    //Jackpot Vert (dégâts massifs sur TOUTE la zone)
    if (Resultat == ERouletteColor::Vert)
    {
        // Multiplicateur x5 si le vert sort
        Multiplicateur = 5.0f;
    }

    //pari Rouge ou Noir réussi
    else if (Resultat == CouleurPariee)
    {
        Multiplicateur = 1.5f;
    }
    else
    {
        //echec du pari, dégâts réduits
        Multiplicateur = 0.5f;
    }
    
    GetWorldTimerManager().ClearTimer(TimerDegatsHandle);
    GetWorldTimerManager().SetTimer(
        TimerDegatsHandle,
        FTimerDelegate::CreateUObject(this, &ATowerRoulette::AppliquerDegatsZone, Multiplicateur),
        2.0f,
        false
    );
}

void ATowerRoulette::AppliquerDegatsZone(float MultiplicateurDegats)
{
    //trouve le target
    AActor* Cible = ChercherCible();
    if (!IsValid(Cible)) return;

    const FVector PositionCible = Cible->GetActorLocation();
    
    const float RayonZone = RouletteData ? RouletteData->SplashRadius : 250.0f;
    const float DegatsFinaux = CurrentDamage * MultiplicateurDegats;

    //effect sur la cible
    if (ImpactZoneEffect)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            GetWorld(),
            ImpactZoneEffect,
            PositionCible,
            FRotator::ZeroRotator
        );
        if (TowerData && TowerData->SoundTir)
        {
            UGameplayStatics::PlaySoundAtLocation(this, TowerData->SoundTir, PositionCible);
        }
    }
    TArray<AActor*> OverlappingActors;
    RangeCollision->GetOverlappingActors(OverlappingActors);

    //attaquer les enemy autour du target
    for (AActor* Actor : OverlappingActors)
    {
        if (IsValid(Actor) && Actor->ActorHasTag(FName("Enemy")))
        {
            //calcul distance
            const float DistanceDeLaCible = FVector::Dist(Actor->GetActorLocation(), PositionCible);
            if (DistanceDeLaCible <= RayonZone)
            {
                UGameplayStatics::ApplyDamage(
                    Actor,
                    DegatsFinaux,
                    GetInstigatorController(),
                    this,
                    UDamageType::StaticClass()
                );
            }
        }
    }
}