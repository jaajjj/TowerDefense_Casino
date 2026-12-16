#pragma once

#include "CoreMinimal.h"
#include "TowerBase.h"
#include "TowerSlot.generated.h"

UENUM(BlueprintType)
enum class ESlotOutcome : uint8
{
	Single   UMETA(DisplayName = "Rien"),
	Pair     UMETA(DisplayName = "Paire"),
	Triple   UMETA(DisplayName = "Triplet")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOnSlotSpinResultSignature, ESlotOutcome, Resultat, int32, Symbole1, int32, Symbole2, int32, Symbole3);

UCLASS()
class TOWERDEFENSE_API ATowerSlot : public ATowerBase
{
	GENERATED_BODY()

public:
	ATowerSlot();
	
	UPROPERTY(BlueprintAssignable, Category = "Machine à Sous|Event")
	FOnSlotSpinResultSignature OnSlotSpinResult;
	
	UFUNCTION(BlueprintCallable, Category = "Machine à Sous")
	void TirerProjectileSlot();

protected:
	virtual void ExecuterAttaque() override;

	//location de départ des projectils
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Composants")
	TObjectPtr<USceneComponent> MuzzleLocation;
	UPROPERTY()
	TObjectPtr<AActor> CibleEnAttente = nullptr;

private:
	ESlotOutcome CalculerTirage(int32& OutSymb1, int32& OutSymb2, int32& OutSymb3) const;
	
	float DegatsEnAttente = 0.0f;
	TSubclassOf<AActor> ProjectileClassEnAttente = nullptr;
};