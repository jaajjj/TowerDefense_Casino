#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TowerDefense/DataAssets/TowerDataAsset.h"
#include "ShopWidget.generated.h"

class UButton;
class UWidget;
class UTextBlock;
class AGameMode_TD;
class ATDPlayerController;
class ATowerBase;

// Type de tour pour la sélection / placement
UENUM(BlueprintType)
enum class ETowerShopType : uint8
{
    Slot        UMETA(DisplayName = "Machine à Sous"),
    Roulette    UMETA(DisplayName = "Roulette"),
    Gumball     UMETA(DisplayName = "Machine à Chewing-Gum")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTowerPurchaseRequestedSignature, ETowerShopType, TowerType, TSubclassOf<ATowerBase>, TowerClass);

UCLASS()
class TOWERDEFENSE_API UShopWidget : public UUserWidget
{
    GENERATED_BODY()

protected:
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;
    
    UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
    UButton* ShopToggleButton;

    UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
    UWidget* ShopPanel; //panel qui s'ouvre

    UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
    UButton* BuySlotButton;

    UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
    UButton* BuyRouletteButton;

    UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
    UButton* BuyGumballButton;

    //tx
    UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
    UTextBlock* SlotCostText;

    UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
    UTextBlock* RouletteCostText;

    UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional))
    UTextBlock* GumballCostText;

    //classes
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shop|Configuration")
    TSubclassOf<ATowerBase> SlotTowerClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shop|Configuration")
    TSubclassOf<ATowerBase> RouletteTowerClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shop|Configuration")
    TSubclassOf<ATowerBase> GumballTowerClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shop|Configuration")
    UTowerDataAsset* SlotDataAsset;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shop|Configuration")
    UTowerDataAsset* RouletteDataAsset;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Shop|Configuration")
    UTowerDataAsset* GumballDataAsset;

    // state
    UPROPERTY(BlueprintReadOnly, Category = "Shop|État")
    bool bIsOpen = true;

    UPROPERTY(BlueprintReadOnly, Category = "Shop|Références")
    AGameMode_TD* AsGameModeTD;

    //pour anim
    UFUNCTION(BlueprintImplementableEvent, Category = "Shop|UI")
    void BP_OnShopToggled(bool bNewIsOpen);

    UFUNCTION(BlueprintImplementableEvent, Category = "Shop|UI")
    void BP_OnAffordabilityUpdated(bool bCanBuySlot, bool bCanBuyRoulette, bool bCanBuyGumball);
    
    UFUNCTION()
    void OnToggleShopClicked();

    UFUNCTION()
    void OnBuySlotClicked();

    UFUNCTION()
    void OnBuyRouletteClicked();

    UFUNCTION()
    void OnBuyGumballClicked();

    UFUNCTION()
    void OnJetonsChanged(int32 NewJetonsAmount);

    void RefreshAffordability(int32 CurrentJetons);
    int32 GetTowerCost(const UTowerDataAsset* DataAsset, int32 DefaultFallback = 100) const;

public:
    //event
    UPROPERTY(BlueprintAssignable, Category = "Shop|Événements")
    FOnTowerPurchaseRequestedSignature OnTowerPurchaseRequested;

    UFUNCTION(BlueprintCallable, Category = "Shop|Actions")
    void ToggleShop();

    UFUNCTION(BlueprintCallable, Category = "Shop|Actions")
    void SetShopOpen(bool bOpen);
    
    UFUNCTION()
    void OnTowerSelectionChanged(ATowerBase* NouvelleTour);
    
    UFUNCTION()
    void OnPlacementCancelled();
};