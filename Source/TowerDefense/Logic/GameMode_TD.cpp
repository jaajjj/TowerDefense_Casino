#include "GameMode_TD.h"
#include "GameInstance_TD.h"
#include "Kismet/GameplayStatics.h"

AGameMode_TD::AGameMode_TD()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AGameMode_TD::BeginPlay()
{
	Super::BeginPlay();
	
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);

	//init
	bIsGameEnded = false;
	CurrentJetons = StartingJetons;
	CurrentBaseHealth = MaxBaseHealth;
	CurrentScore = 0;
	CurrentWave = 0;

	OnJetonsChanged.Broadcast(CurrentJetons);
	OnBaseHealthChanged.Broadcast(CurrentBaseHealth, MaxBaseHealth);
}

void AGameMode_TD::AjouterJetons(int32 Amount)
{
	if (bIsGameEnded || Amount <= 0) return;

	CurrentJetons += Amount;
	CurrentScore += Amount * 10; //gagner des jetons augmente le score
	OnJetonsChanged.Broadcast(CurrentJetons);
	
	if (SoundGainJetons)
	{
		UGameplayStatics::PlaySound2D(this, SoundGainJetons);
	}
}

bool AGameMode_TD::DepenserJetons(int32 Cost)
{
	if (bIsGameEnded || Cost <= 0 || CurrentJetons < Cost)
	{
		return false; //pas assez de jetons
	}

	CurrentJetons -= Cost;
	OnJetonsChanged.Broadcast(CurrentJetons);
	return true;
}

void AGameMode_TD::InfligerDegatsAuCasino(int32 DamageAmount)
{
	if (bIsGameEnded || DamageAmount <= 0) return;

	CurrentBaseHealth = FMath::Clamp(CurrentBaseHealth - DamageAmount, 0, MaxBaseHealth);
	OnBaseHealthChanged.Broadcast(CurrentBaseHealth, MaxBaseHealth);

	if (CurrentBaseHealth <= 0)
	{
		DeclencherFinDePartie(false); //perdu
	}
	
	if (SoundDegatsCasino)
	{
		UGameplayStatics::PlaySound2D(this, SoundDegatsCasino);
	}
}

void AGameMode_TD::DeclencherFinDePartie(bool bVictory)
{
	if (bIsGameEnded) return;
	bIsGameEnded = true;

	//save
	if (UGameInstance_TD* GI = Cast<UGameInstance_TD>(UGameplayStatics::GetGameInstance(GetWorld())))
	{
		GI->EnregistrerResultatPartie(CurrentScore, CurrentWave);
		if (!bVictory)
		{
			if (!bVictory) GI->EffetDefaiteMusique(2.0f);
		}
	}

	OnGameOver.Broadcast(bVictory);
}