#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameMode_TD.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnJetonsChangedSignature, int32, NewJetonsAmount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBaseHealthChangedSignature, int32, CurrentHP, int32, MaxHP);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGameOverSignature, bool, bIsVictory);

class USoundBase;

UCLASS()
class TOWERDEFENSE_API AGameMode_TD : public AGameModeBase
{
    GENERATED_BODY()

public:
    AGameMode_TD();

    virtual void BeginPlay() override;

    //économie
    UFUNCTION(BlueprintCallable, Category = "Casino|Économie")
    void AjouterJetons(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Casino|Économie")
    bool DepenserJetons(int32 Cost);

    UFUNCTION(BlueprintPure, Category = "Casino|Économie")
    int32 GetCurrentJetons() const { return CurrentJetons; }

    //règles & PV du Casino
    UFUNCTION(BlueprintCallable, Category = "Casino|Règles")
    void InfligerDegatsAuCasino(int32 DamageAmount);

    UFUNCTION(BlueprintCallable, Category = "Casino|Règles")
    void DeclencherFinDePartie(bool bVictory);
    
    UFUNCTION(BlueprintCallable, Category = "Casino|Règles")
    void DefinirVagueActuelle(int32 NouvelleVague) { CurrentWave = NouvelleVague; }

    UFUNCTION(BlueprintPure, Category = "Casino|Règles")
    int32 GetCurrentWave() const { return CurrentWave; }

    //évents pour le Widget Blueprint (UI)
    UPROPERTY(BlueprintAssignable, Category = "Casino|Événements UI")
    FOnJetonsChangedSignature OnJetonsChanged;

    UPROPERTY(BlueprintAssignable, Category = "Casino|Événements UI")
    FOnBaseHealthChangedSignature OnBaseHealthChanged;

    UPROPERTY(BlueprintAssignable, Category = "Casino|Événements UI")
    FOnGameOverSignature OnGameOver;

protected:
    //jetons
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Casino|Configuration")
    int32 StartingJetons = 250;

    //pv
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Casino|Configuration")
    int32 MaxBaseHealth = 10;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Casino|état")
    int32 CurrentJetons = 0;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Casino|état")
    int32 CurrentBaseHealth = 0;
    
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Casino|état")
    int32 CurrentScore = 0;
    
    UFUNCTION(BlueprintPure) int32 GetCurrentScore() const { return CurrentScore; }

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Casino|état")
    int32 CurrentWave = 0;

    bool bIsGameEnded = false;
    
    //sons 
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Casino|Audio")
    TObjectPtr<USoundBase> SoundGainJetons;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Casino|Audio")
    TObjectPtr<USoundBase> SoundDegatsCasino;
    
};