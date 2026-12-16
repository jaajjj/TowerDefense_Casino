#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TDPlayerController.generated.h"

class ATowerBase;
class USoundBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSelectedTowerChangedSignature, ATowerBase*, NewSelectedTower);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTowerPlacementCancelledSignature);

UCLASS()
class TOWERDEFENSE_API ATDPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ATDPlayerController();

	virtual void PlayerTick(float DeltaTime) override;
	virtual void SetupInputComponent() override;

	UPROPERTY(BlueprintAssignable, Category = "Tour|Sélection")
	FOnSelectedTowerChangedSignature OnSelectedTowerChanged;
	
	UFUNCTION(BlueprintPure, Category = "Tour|Sélection")
	ATowerBase* GetSelectedTower() const { return SelectedTower; }

	UFUNCTION(BlueprintCallable, Category = "Tour|Sélection")
	void SetSelectedTower(ATowerBase* NewSelectedTower);

	//gestion du preview
	UPROPERTY(BlueprintAssignable, Category = "Tour|Placement")
	FOnTowerPlacementCancelledSignature OnTowerPlacementCancelled;

	UFUNCTION(BlueprintCallable, Category = "Tour|Placement")
	void CommencerPlacement(TSubclassOf<ATowerBase> TowerClass, int32 Cout);

	UFUNCTION(BlueprintCallable, Category = "Tour|Placement")
	void AnnulerPlacement(bool bReouvrirShop = true);

	UFUNCTION(BlueprintCallable, Category = "Tour|Placement")
	void ConfirmerPlacement();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tour|Placement")
	TObjectPtr<UMaterialInterface> PreviewGhostMaterial;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tour|Placement")
	float GroundZ = 10.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tour|Placement")
	float GridSnapSize = 10.0f;
	
	//sons
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tour|Audio")
	TObjectPtr<USoundBase> SoundPoseTour;
	
private:
	UPROPERTY(Transient, BlueprintReadOnly, Category = "Tour|Sélection", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<ATowerBase> SelectedTower;

	//gestion du preview
	UPROPERTY(Transient)
	TObjectPtr<ATowerBase> ActivePreviewTower;

	bool bIsPlacing = false;
	bool bPlacementValide = false;
	int32 PendingCost = 0;

	void OnLeftClickPressed();
	void OnRightClickPressed();
	bool CalculerPositionCurseurSurSol(FVector& OutPosition) const;
	bool VerifierEmplacementValide(const FVector& Emplacement);
};
