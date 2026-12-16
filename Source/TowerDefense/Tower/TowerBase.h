#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TowerBase.generated.h"

class UTowerDataAsset;
class USphereComponent;
class UStaticMeshComponent;
class UBoxComponent;

UCLASS(Abstract) //empêche de poser la classe mère brute dans le niveau
class TOWERDEFENSE_API ATowerBase : public AActor
{
    GENERATED_BODY()

public:
    ATowerBase();
    //gestion du preview
    void ActiverModePreview(UMaterialInterface* InPreviewMaterial);
    void MettreAJourCouleurPreview(bool bValide);
    void ConfirmerPlacement();

    //level up
    UFUNCTION(BlueprintCallable, Category = "Tour|Amélioration")
    virtual void AmeliorerTour();

    UFUNCTION(BlueprintPure, Category = "Tour|Économie")
    int32 GetUpgradeCost() const;
    
    UFUNCTION(BlueprintPure, Category = "Tour|Économie")
    int32 GetSellPrice();

    UFUNCTION(BlueprintPure, Category = "Tour|Stats")
    int32 GetCurrentLevel() const { return CurrentLevel; }

    UFUNCTION(BlueprintPure, Category = "Tour|Stats")
    float GetCurrentRange() const;
    
    UFUNCTION(BlueprintPure, Category = "Tour|Stats")
    int32 GetMaxLevel() const { return MaxLevel; }
    
    UFUNCTION(BlueprintCallable, Category = "Tour|Sélection")
    void AfficherIndicateurPortee(bool bAfficher);
    
    //box pour tester la collision
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Composants|Placement")
    TObjectPtr<UBoxComponent> FootprintBox;


protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    virtual void Tick(float DeltaTime) override;
    
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Composants")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Composants")
    TObjectPtr<UStaticMeshComponent> MeshComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Composants")
    TObjectPtr<USphereComponent> RangeCollision;
    
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Composants")
    TObjectPtr<UStaticMeshComponent> RangeIndicatorMesh;
    
    //plane 
    UPROPERTY(EditDefaultsOnly, Category = "Components")
    UStaticMesh* PlaneMeshAsset;
    
    UPROPERTY(EditDefaultsOnly, Category = "Components")
    UMaterial* RangeMaterial;
    
    //hitbox du click
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Composants|Sélection")
    TObjectPtr<UBoxComponent> SelectionCollision;


    //conf du data asset
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Configuration")
    TObjectPtr<UTowerDataAsset> TowerData;

    //stats
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "État")
    int32 CurrentLevel = 1;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "État")
    float CurrentDamage = 0.0f;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "État")
    float CurrentRange = 0.0f;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "État")
    float CurrentCooldown = 1.0f;
    
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Tour|Stats")
    int32 MaxLevel = 5;

    //cible
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Combat")
    TObjectPtr<AActor> CurrentTarget;
    FTimerHandle AttackTimerHandle;
    void UpdateStatsFromData();
    AActor* ChercherCible();
    bool bPeutAttaquer = true;
    void ResetCooldown();

    //fonction redéfini par mles classes enfants
    virtual void ExecuterAttaque();
    
private : 
    bool bEnModePreview = false;

    UPROPERTY(Transient)
    TObjectPtr<UMaterialInstanceDynamic> PreviewDynMaterial;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UMaterialInterface>> OriginalMaterials;
};