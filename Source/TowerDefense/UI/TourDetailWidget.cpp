#include "TourDetailWidget.h"
#include "Components/Button.h"
#include "TowerDefense/Logic/TDPlayerController.h" 
#include "TowerDefense/Logic/GameMode_TD.h"
#include "Kismet/GameplayStatics.h"

void UTourDetailWidget::NativeConstruct()
{
    Super::NativeConstruct();

    //bind les btns
    if (GambleRed) GambleRed->OnClicked.AddDynamic(this, &UTourDetailWidget::OnGambleRedClicked);
    if (GambleBlack) GambleBlack->OnClicked.AddDynamic(this, &UTourDetailWidget::OnGambleBlackClicked);
    if (GambleGreen) GambleGreen->OnClicked.AddDynamic(this, &UTourDetailWidget::OnGambleGreenClicked);
    
    if (UpgradeButton) UpgradeButton->OnClicked.AddDynamic(this, &UTourDetailWidget::OnUpgradeButtonClicked);
    if (SellButton) SellButton->OnClicked.AddDynamic(this, &UTourDetailWidget::OnSellButtonClicked);

    AsGameModeTD = Cast<AGameMode_TD>(UGameplayStatics::GetGameMode(GetWorld()));

    if (ATDPlayerController* TDController = Cast<ATDPlayerController>(GetWorld()->GetFirstPlayerController()))
    {
        TDController->OnSelectedTowerChanged.AddDynamic(this, &UTourDetailWidget::OnSelectedTowerChanged);
    }
}

void UTourDetailWidget::OnSelectedTowerChanged(ATowerBase* NouvelleTour)
{
    NewSelectedTower = NouvelleTour;
    
    bool bIsValid = (NewSelectedTower != nullptr);
    bool bIsRoulette = false;

    if (bIsValid)
    {
        if (ATowerRoulette* TowerRoulette = Cast<ATowerRoulette>(NewSelectedTower))
        {
            bIsRoulette = true;
            UpdateGambleButtons(TowerRoulette->CouleurPariee);
        }
        UpdateUI();
    }
    BP_OnTowerSelectionUpdated(bIsValid, bIsRoulette);
    
    
}

void UTourDetailWidget::OnUpgradeButtonClicked()
{
    if (NewSelectedTower && AsGameModeTD)
    {
        int32 Cost = NewSelectedTower->GetUpgradeCost();
        
        //verif jeton
        if (AsGameModeTD->GetCurrentJetons() >= Cost)
        {
            NewSelectedTower->AmeliorerTour();
            AsGameModeTD->DepenserJetons(Cost);
            UpdateUI();
        }
    }
}

void UTourDetailWidget::OnSellButtonClicked()
{
    if (NewSelectedTower && AsGameModeTD)
    {
        int32 SellPrice = NewSelectedTower->GetSellPrice();
        AsGameModeTD->AjouterJetons(SellPrice);
        ATowerBase* TourADetruire = NewSelectedTower;
        if (ATDPlayerController* TDController = Cast<ATDPlayerController>(GetWorld()->GetFirstPlayerController()))
        {
            TDController->SetSelectedTower(nullptr);
        }
        if (TourADetruire)
        {
            TourADetruire->Destroy();
        }
    }
}

void UTourDetailWidget::UpdateGambleButtons(ERouletteColor CouleurPariee)
{
    if (GambleRed && GambleBlack && GambleGreen)
    {
       GambleRed->SetIsEnabled(CouleurPariee != ERouletteColor::Rouge);
       GambleBlack->SetIsEnabled(CouleurPariee != ERouletteColor::Noir);
       GambleGreen->SetIsEnabled(CouleurPariee != ERouletteColor::Vert);
    }
}

void UTourDetailWidget::OnGambleRedClicked()
{
    if (ATowerRoulette* TowerRoulette = Cast<ATowerRoulette>(NewSelectedTower))
    {
       TowerRoulette->DefinirPariJoueur(ERouletteColor::Rouge);
       UpdateGambleButtons(ERouletteColor::Rouge);
    }
}

void UTourDetailWidget::OnGambleBlackClicked()
{
    if (ATowerRoulette* TowerRoulette = Cast<ATowerRoulette>(NewSelectedTower))
    {
       TowerRoulette->DefinirPariJoueur(ERouletteColor::Noir);
       UpdateGambleButtons(ERouletteColor::Noir);
    }
}

void UTourDetailWidget::OnGambleGreenClicked()
{
    if (ATowerRoulette* TowerRoulette = Cast<ATowerRoulette>(NewSelectedTower))
    {
       TowerRoulette->DefinirPariJoueur(ERouletteColor::Vert);
       UpdateGambleButtons(ERouletteColor::Vert);
    }
}

