#include "ShopWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/Widget.h"
#include "Kismet/GameplayStatics.h"
#include "TowerDefense/Logic/GameMode_TD.h"
#include "TowerDefense/Logic/TDPlayerController.h"
#include "TowerDefense/Tower/TowerBase.h"

void UShopWidget::NativeConstruct()
{
    Super::NativeConstruct();
    if (ShopToggleButton)
    {
        ShopToggleButton->OnClicked.AddDynamic(this, &UShopWidget::OnToggleShopClicked);
    }
    if (BuySlotButton)
    {
        BuySlotButton->OnClicked.AddDynamic(this, &UShopWidget::OnBuySlotClicked);
    }
    if (BuyRouletteButton)
    {
        BuyRouletteButton->OnClicked.AddDynamic(this, &UShopWidget::OnBuyRouletteClicked);
    }
    if (BuyGumballButton)
    {
        BuyGumballButton->OnClicked.AddDynamic(this, &UShopWidget::OnBuyGumballClicked);
    }
    
    AsGameModeTD = Cast<AGameMode_TD>(UGameplayStatics::GetGameMode(GetWorld()));
    if (AsGameModeTD)
    {
        AsGameModeTD->OnJetonsChanged.AddDynamic(this, &UShopWidget::OnJetonsChanged);
        RefreshAffordability(AsGameModeTD->GetCurrentJetons());
    }
    
    //format de "Prix : 100"
    auto FormatCost = [](int32 Cost) -> FText {
        return FText::Format(FText::FromString(TEXT("Prix : {0}")), FText::AsNumber(Cost));
    };

    if (SlotCostText)
    {
        SlotCostText->SetText(FormatCost(GetTowerCost(SlotDataAsset, 100)));
    }
    if (RouletteCostText)
    {
        RouletteCostText->SetText(FormatCost(GetTowerCost(RouletteDataAsset, 150)));
    }
    if (GumballCostText)
    {
        GumballCostText->SetText(FormatCost(GetTowerCost(GumballDataAsset, 75)));
    }
    
    bIsOpen = true;
    
    if (ATDPlayerController* PC = Cast<ATDPlayerController>(GetWorld()->GetFirstPlayerController()))
    {
        PC->OnSelectedTowerChanged.AddDynamic(this, &UShopWidget::OnTowerSelectionChanged);
        PC->OnTowerPlacementCancelled.AddDynamic(this, &UShopWidget::OnPlacementCancelled);
    }
}

void UShopWidget::NativeDestruct()
{
    if (ATDPlayerController* PC = Cast<ATDPlayerController>(GetWorld()->GetFirstPlayerController()))
    {
        PC->OnSelectedTowerChanged.RemoveDynamic(this, &UShopWidget::OnTowerSelectionChanged);
        PC->OnTowerPlacementCancelled.RemoveDynamic(this, &UShopWidget::OnPlacementCancelled);
    }
    Super::NativeDestruct();
}

void UShopWidget::OnTowerSelectionChanged(ATowerBase* NouvelleTour)
{
    if (NouvelleTour != nullptr && bIsOpen)
    {
        SetShopOpen(false);
    }
}

void UShopWidget::OnToggleShopClicked()
{
    ToggleShop();
}

void UShopWidget::ToggleShop()
{
    SetShopOpen(!bIsOpen);
}

void UShopWidget::SetShopOpen(bool bOpen)
{
    if (bIsOpen == bOpen)
    {
        return;
    }
    
    bIsOpen = bOpen;
    if (bIsOpen)
    {
        //deselec la tour
        if (ATDPlayerController* PC = Cast<ATDPlayerController>(GetWorld()->GetFirstPlayerController()))
        {
            PC->SetSelectedTower(nullptr);
        }
    }
    BP_OnShopToggled(bIsOpen);
}

void UShopWidget::OnJetonsChanged(int32 NewJetonsAmount)
{
    RefreshAffordability(NewJetonsAmount);
}

//gestion achat 
int32 UShopWidget::GetTowerCost(const UTowerDataAsset* DataAsset, int32 DefaultFallback) const
{
    return DataAsset ? DataAsset->BuyCost : DefaultFallback;
}

void UShopWidget::RefreshAffordability(int32 CurrentJetons)
{
    const int32 CostSlot = GetTowerCost(SlotDataAsset, 100);
    const int32 CostRoulette = GetTowerCost(RouletteDataAsset, 150);
    const int32 CostGumball = GetTowerCost(GumballDataAsset, 75);

    const bool bCanBuySlot = (CurrentJetons >= CostSlot);
    const bool bCanBuyRoulette = (CurrentJetons >= CostRoulette);
    const bool bCanBuyGumball = (CurrentJetons >= CostGumball);

    if (BuySlotButton)     BuySlotButton->SetIsEnabled(bCanBuySlot);
    if (BuyRouletteButton) BuyRouletteButton->SetIsEnabled(bCanBuyRoulette);
    if (BuyGumballButton)  BuyGumballButton->SetIsEnabled(bCanBuyGumball);

    BP_OnAffordabilityUpdated(bCanBuySlot, bCanBuyRoulette, bCanBuyGumball);
}


void UShopWidget::OnBuySlotClicked()
{
    if (!AsGameModeTD || !SlotTowerClass) return;

    const int32 Cost = GetTowerCost(SlotDataAsset, 100);
    if (AsGameModeTD->GetCurrentJetons() >= Cost)
    {
        if (ATDPlayerController* PC = Cast<ATDPlayerController>(GetWorld()->GetFirstPlayerController()))
        {
            PC->CommencerPlacement(SlotTowerClass, Cost);
            SetShopOpen(false);
        }
    }
}

void UShopWidget::OnBuyRouletteClicked()
{
    if (!AsGameModeTD || !RouletteTowerClass) return;

    const int32 Cost = GetTowerCost(RouletteDataAsset, 150);
    if (AsGameModeTD->GetCurrentJetons() >= Cost)
    {
        if (ATDPlayerController* PC = Cast<ATDPlayerController>(GetWorld()->GetFirstPlayerController()))
        {
            PC->CommencerPlacement(RouletteTowerClass, Cost);
            SetShopOpen(false);
        }
    }
}

void UShopWidget::OnBuyGumballClicked()
{
    if (!AsGameModeTD || !GumballTowerClass) return;

    const int32 Cost = GetTowerCost(GumballDataAsset, 75);
    if (AsGameModeTD->GetCurrentJetons() >= Cost)
    {
        if (ATDPlayerController* PC = Cast<ATDPlayerController>(GetWorld()->GetFirstPlayerController()))
        {
            PC->CommencerPlacement(GumballTowerClass, Cost);
            SetShopOpen(false);
        }
    }
}

void UShopWidget::OnPlacementCancelled()
{
    SetShopOpen(true);
}

