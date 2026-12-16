#include "GameInstance_TD.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

void UGameInstance_TD::EnregistrerResultatPartie(int32 FinalScore, int32 WaveReached)
{
	if (FinalScore > BestScore) BestScore = FinalScore;
	if (WaveReached > HighestWaveReached) HighestWaveReached = WaveReached;
}

void UGameInstance_TD::JouerMusique(USoundBase* NouvelleMusique, float FadeDuration)
{
	if (!NouvelleMusique || !GetWorld()) return;
	GetTimerManager().ClearTimer(DefeatPitchTimerHandle);

	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);

	if (IsValid(CurrentMusicComponent) && CurrentMusicComponent->IsPlaying() && CurrentMusicComponent->GetSound() == NouvelleMusique)
	{
		CurrentMusicComponent->SetPitchMultiplier(1.0f);
		CurrentMusicComponent->SetVolumeMultiplier(1.0f);
		return;
	}

	if (IsValid(CurrentMusicComponent) && CurrentMusicComponent->IsPlaying())
	{
		CurrentMusicComponent->Stop(); // Stop net pour éviter qu'elle bave ralentie
	}
	CurrentMusicComponent = UGameplayStatics::SpawnSound2D(GetWorld(), NouvelleMusique, 1.0f);
	if (CurrentMusicComponent)
	{
		CurrentMusicComponent->SetPitchMultiplier(1.0f);
		CurrentMusicComponent->FadeIn(FadeDuration, 1.0f);
	}
}

void UGameInstance_TD::ArreterMusique(float FadeOutDuration)
{
	if (IsValid(CurrentMusicComponent) && CurrentMusicComponent->IsPlaying())
	{
		CurrentMusicComponent->FadeOut(FadeOutDuration, 0.0f);
	}
}

void UGameInstance_TD::EffetDefaiteMusique(float Duree)
{
	if (!IsValid(CurrentMusicComponent) || !CurrentMusicComponent->IsPlaying()) return;

	DefeatDuration = FMath::Max(0.1f, Duree);
	DefeatTimerElapsed = 0.0f;

	GetTimerManager().ClearTimer(DefeatPitchTimerHandle);
	GetTimerManager().SetTimer(DefeatPitchTimerHandle, this, &UGameInstance_TD::TickRalentissementMusique, 0.05f, true);
}

void UGameInstance_TD::TickRalentissementMusique()
{
	DefeatTimerElapsed += 0.05f;
	const float Alpha = FMath::Clamp(DefeatTimerElapsed / DefeatDuration, 0.0f, 1.0f);

	if (IsValid(CurrentMusicComponent))
	{
		CurrentMusicComponent->SetPitchMultiplier(FMath::Lerp(1.0f, 0.25f, Alpha));
	}

	if (Alpha >= 1.0f)
	{
		GetTimerManager().ClearTimer(DefeatPitchTimerHandle);
	}
}