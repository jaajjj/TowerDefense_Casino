#pragma once

#include "CoreMinimal.h"
#include "TowerBase.h"
#include "TowerRoulette.generated.h"
class URouletteTowerDataAsset;

class UStaticMeshComponent;
class USceneComponent;
class UNiagaraSystem;

UENUM(BlueprintType)
enum class ERouletteColor : uint8
{
	Rouge   UMETA(DisplayName = "Rouge"),
	Noir    UMETA(DisplayName = "Noir"),
	Vert    UMETA(DisplayName = "Vert")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRouletteSpinSignature, ERouletteColor, ResultatCouleur);

UCLASS()
class TOWERDEFENSE_API ATowerRoulette : public ATowerBase
{
	GENERATED_BODY()

public:
	ATowerRoulette();

	//pari sur couleur en UI
	UFUNCTION(BlueprintCallable, Category = "Roulette")
	void DefinirPariJoueur(ERouletteColor NouvelleCouleur) { CouleurPariee = NouvelleCouleur; }
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Roulette|Pari")
	ERouletteColor CouleurPariee = ERouletteColor::Rouge;

protected:
	virtual void ExecuterAttaque() override;
	virtual void BeginPlay() override;
	
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Roulette|Effets")
	UNiagaraSystem* ImpactZoneEffect;
	
	UPROPERTY(BlueprintAssignable, Category = "Roulette|Événements")
	FOnRouletteSpinSignature OnRouletteSpin;
	
	UFUNCTION(BlueprintCallable, Category = "Roulette")
	void AppliquerDegatsZone(float MultiplicateurDegats);
	
	UPROPERTY(Transient)
	const URouletteTowerDataAsset* RouletteData = nullptr;

private:
	ERouletteColor TirerCouleurAleatoire() const;
	FTimerHandle TimerDegatsHandle;
};