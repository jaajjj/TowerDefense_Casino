#include "TowerGumBall.h"
#include "TowerDefense/DataAssets/GumballTowerDataAsset.h"
#include "../Projectile/ProjectileBase.h"
#include "Kismet/GameplayStatics.h"

ATowerGumBall::ATowerGumBall()
{
	// Composant indiquant l'endroit exact d'où sort le projectile
	MuzzleLocation = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzleLocation"));
	MuzzleLocation->SetupAttachment(RootComponent);
}

void ATowerGumBall::BeginPlay()
{
	Super::BeginPlay();
	GumballData = Cast<UGumballTowerDataAsset>(TowerData);
}

void ATowerGumBall::ExecuterAttaque()
{
	//check cible
	if (!IsValid(CurrentTarget))
	{
		CurrentTarget = ChercherCible();
	}
	if (!IsValid(CurrentTarget)) return;

	if (!GumballData || !GumballData->ProjectileClass) return;

	//Calcul de la trajectoire de départ vers la cible
	const FVector SpawnLoc = MuzzleLocation->GetComponentLocation();
	const FRotator SpawnRot = (CurrentTarget->GetActorLocation() - SpawnLoc).Rotation();
	const FTransform SpawnTransform(SpawnRot, SpawnLoc);

	//Instanciation du chewing-gum
	AProjectileBase* Projectile = GetWorld()->SpawnActorDeferred<AProjectileBase>(
		GumballData->ProjectileClass,
		SpawnTransform,
		this,
		GetInstigator()
	);

	if (Projectile)
	{
		Projectile->Initialiser(CurrentDamage, CurrentTarget);
		Projectile->FinishSpawning(SpawnTransform);
		if (TowerData && TowerData->SoundTir)
		{
			UGameplayStatics::PlaySoundAtLocation(this, TowerData->SoundTir, GetActorLocation());
		}

		OnGumBallFired.Broadcast();
	}
}