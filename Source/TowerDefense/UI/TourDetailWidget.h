#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TowerDefense/Tower/TowerBase.h"
#include "TowerDefense/Tower/TowerRoulette.h"
#include "Components/TextBlock.h"
#include "TourDetailWidget.generated.h"

class UButton;
class ATDPlayerController; 
class AGameMode_TD;        

UCLASS()
class TOWERDEFENSE_API UTourDetailWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	//var et btn UI
	UPROPERTY(meta = (BindWidget))
	UButton* GambleRed;

	UPROPERTY(meta = (BindWidget))
	UButton* GambleBlack;

	UPROPERTY(meta = (BindWidget))
	UButton* GambleGreen;

	UPROPERTY(meta = (BindWidget))
	UButton* UpgradeButton;

	UPROPERTY(meta = (BindWidget))
	UButton* SellButton;
	
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* TowerNameText;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* LevelValue;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* UpgradeCostValue;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* DpsValue;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	UTextBlock* RangeValue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tower")
	ATowerBase* NewSelectedTower;
    
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	AGameMode_TD* AsGameModeTD;


	UFUNCTION(BlueprintImplementableEvent, Category = "Tower UI")
	void BP_OnTowerSelectionUpdated(bool bIsValid, bool bIsRoulette);
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Tower UI")
	void UpdateUI();

	//logique
	UFUNCTION()
	void OnSelectedTowerChanged(ATowerBase* NouvelleTour);

	UFUNCTION()
	void OnGambleRedClicked();
	UFUNCTION()
	void OnGambleBlackClicked();
	UFUNCTION()
	void OnGambleGreenClicked();
    
	UFUNCTION()
	void OnUpgradeButtonClicked();
	UFUNCTION()
	void OnSellButtonClicked();

	UFUNCTION(BlueprintCallable)
	void UpdateGambleButtons(ERouletteColor CouleurPariee);
};