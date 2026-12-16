#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "GameInstance_TD.generated.h"

class UAudioComponent;
class USoundBase;

UCLASS()
class TOWERDEFENSE_API UGameInstance_TD : public UGameInstance
{
    GENERATED_BODY()

public:
    //save
    UPROPERTY(BlueprintReadWrite, VisibleAnywhere, Category = "Casino|Progression")
    int32 BestScore = 0;

    UPROPERTY(BlueprintReadWrite, VisibleAnywhere, Category = "Casino|Progression")
    int32 HighestWaveReached = 0;

    UFUNCTION(BlueprintCallable, Category = "Casino|Progression")
    void EnregistrerResultatPartie(int32 FinalScore, int32 WaveReached);

    //music
    UFUNCTION(BlueprintCallable, Category = "Casino|Audio")
    void JouerMusique(USoundBase* NouvelleMusique, float FadeDuration = 1.5f);

    UFUNCTION(BlueprintCallable, Category = "Casino|Audio")
    void ArreterMusique(float FadeOutDuration = 1.0f);
    
    UFUNCTION(BlueprintCallable, Category = "Casino|Audio")
    void EffetDefaiteMusique(float Duree = 2.0f);

protected:
    UPROPERTY(Transient)
    TObjectPtr<UAudioComponent> CurrentMusicComponent;
    
    FTimerHandle DefeatPitchTimerHandle;
    float DefeatTimerElapsed = 0.0f;
    float DefeatDuration = 2.0f;

    UPROPERTY(Transient)
    TObjectPtr<USoundBase> PendingDefeatMusic = nullptr;

    void TickRalentissementMusique();
};