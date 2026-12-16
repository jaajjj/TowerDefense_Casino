#include "TowerBase.h"
#include "../DataAssets/TowerDataAsset.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

ATowerBase::ATowerBase()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.1f; //Tick à 10 fois par seconde

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    RootComponent = SceneRoot;

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComponent->SetupAttachment(RootComponent);
    
    RangeIndicatorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RangeIndicatorMesh"));
    RangeIndicatorMesh->SetupAttachment(RootComponent);
    RangeIndicatorMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    RangeCollision = CreateDefaultSubobject<USphereComponent>(TEXT("RangeCollision"));
    RangeCollision->SetupAttachment(RootComponent);
    RangeCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    RangeCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
    RangeCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    
    SelectionCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("SelectionCollision"));
    SelectionCollision->SetupAttachment(RootComponent);
    SelectionCollision->SetBoxExtent(FVector(100.0f, 100.0f, 150.0f));
    SelectionCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    SelectionCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
    SelectionCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
    SelectionCollision->SetGenerateOverlapEvents(false);

    FootprintBox = CreateDefaultSubobject<UBoxComponent>(TEXT("FootprintBox"));
    FootprintBox->SetupAttachment(RootComponent);
    FootprintBox->SetBoxExtent(FVector(45.0f, 45.0f, 30.0f));
    FootprintBox->SetRelativeLocation(FVector(0.0f, 0.0f, 30.0f));
    FootprintBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    FootprintBox->SetCollisionResponseToAllChannels(ECR_Overlap);
    FootprintBox->SetCollisionResponseToChannel(ECC_Visibility, ECR_Ignore);
    FootprintBox->SetGenerateOverlapEvents(true);
}

void ATowerBase::BeginPlay()
{
    Super::BeginPlay();
    RangeIndicatorMesh->SetHiddenInGame(true);
    if (PlaneMeshAsset)
    {
        RangeIndicatorMesh->SetStaticMesh(PlaneMeshAsset);
    }
    if (RangeMaterial)
    {
        RangeIndicatorMesh->CreateDynamicMaterialInstance(0, RangeMaterial);
    }
    //setup data
    if (TowerData)
    {
        UpdateStatsFromData();
    }
}

void ATowerBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (bEnModePreview) return;
    if (!IsValid(CurrentTarget) || GetDistanceTo(CurrentTarget) > CurrentRange || !CurrentTarget->ActorHasTag(FName("Enemy")))
    {
        CurrentTarget = nullptr;
        ChercherCible();
    }

    //tire
    if (IsValid(CurrentTarget) && bPeutAttaquer)
    {
        bPeutAttaquer = false;
        ExecuterAttaque();

        //lance le timer
        GetWorldTimerManager().SetTimer(
            AttackTimerHandle, 
            this, 
            &ATowerBase::ResetCooldown, 
            CurrentCooldown, 
            false 
        );
    }
}

void ATowerBase::UpdateStatsFromData()
{
    if (!TowerData) return;

    MaxLevel = TowerData->MaxLevel;
    
    CurrentLevel = FMath::Clamp(CurrentLevel, 1, MaxLevel);
    
    const int32 LevelAvant = CurrentLevel - 1;
    CurrentDamage = TowerData->BaseDamage * FMath::Pow(TowerData->DamageMultParLevel, LevelAvant);
    CurrentRange = TowerData->AttackRange * FMath::Pow(TowerData->RangeMultParLevel, LevelAvant);
    CurrentCooldown = TowerData->AttackCooldown * FMath::Pow(TowerData->CooldownMultParLevel, LevelAvant);

    RangeCollision->SetSphereRadius(CurrentRange);
    
    if (RangeIndicatorMesh->GetStaticMesh())
    {
        FBox MeshBounds = RangeIndicatorMesh->GetStaticMesh()->GetBoundingBox();
        float BaseRadius = MeshBounds.GetExtent().X; 

        if (BaseRadius > 0.0f)
        {
            float ExactScale = CurrentRange / BaseRadius;
            FVector Scale = FVector(ExactScale, ExactScale, 0.01f);
            RangeIndicatorMesh->SetRelativeScale3D(Scale);  
            
            UMaterialInstanceDynamic* DynMat = Cast<UMaterialInstanceDynamic>(RangeIndicatorMesh->GetMaterial(0));
            if (DynMat)
            {
                DynMat->SetScalarParameterValue(FName("ScaleMultiplier"), ExactScale);
            }
        }
    }
}

AActor* ATowerBase::ChercherCible()
{
    TArray<AActor*> OverlappingActors;
    RangeCollision->GetOverlappingActors(OverlappingActors);

    AActor* BestTarget = nullptr;
    float ClosestDistance = MAX_FLT;

    for (AActor* Actor : OverlappingActors)
    {
        if (!IsValid(Actor) || Actor == this) continue;

        //verif le tag
        if (Actor->ActorHasTag(FName("Enemy")))
        {
            const float Dist = GetDistanceTo(Actor);
            if (Dist < ClosestDistance)
            {
                ClosestDistance = Dist;
                BestTarget = Actor;
            }
        }
    }
    CurrentTarget = BestTarget;
    return CurrentTarget;
}

float ATowerBase::GetCurrentRange() const
{ 
    if (CurrentRange > 0.0f) return CurrentRange;
    return TowerData ? TowerData->AttackRange : 0.0f; 
}

void ATowerBase::AfficherIndicateurPortee(bool bAfficher)
{
    if (RangeIndicatorMesh)
    {
        RangeIndicatorMesh->SetHiddenInGame(!bAfficher);
    }
}


void ATowerBase::ExecuterAttaque()
{
    //a définir dans les clases enfants ;)
}

void ATowerBase::AmeliorerTour()
{
    if (CurrentLevel>=MaxLevel)
    {
        return;
    }
    CurrentLevel++;
    UpdateStatsFromData();
}

int32 ATowerBase::GetUpgradeCost() const
{
    if (!TowerData || CurrentLevel>=MaxLevel) return 0;
    return FMath::RoundToInt(TowerData->BuyCost * FMath::Pow(TowerData->UpgradeCostMultiplier, CurrentLevel - 1));
}

int32 ATowerBase::GetSellPrice()
{
    int PrixTot = TowerData->BuyCost * FMath::Pow(TowerData->UpgradeCostMultiplier, CurrentLevel-1); 
    return PrixTot/1.5;
}

void ATowerBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    GetWorldTimerManager().ClearTimer(AttackTimerHandle);
    Super::EndPlay(EndPlayReason);
}

void ATowerBase::ResetCooldown()
{
    bPeutAttaquer = true;
}

//gestion de la preview 
void ATowerBase::ActiverModePreview(UMaterialInterface* InPreviewMaterial)
{
    bEnModePreview = true;
    SetActorTickEnabled(false);
    bPeutAttaquer = false;

    //pause la collision
    if (RangeCollision) RangeCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    if (SelectionCollision) SelectionCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    AfficherIndicateurPortee(true);

    //save des vrai mat
    if (MeshComponent)
    {
        OriginalMaterials.Empty();
        for (int32 i = 0; i < MeshComponent->GetNumMaterials(); ++i)
        {
            OriginalMaterials.Add(MeshComponent->GetMaterial(i));
        }

        if (InPreviewMaterial)
        {
            PreviewDynMaterial = UMaterialInstanceDynamic::Create(InPreviewMaterial, this);
            for (int32 i = 0; i < MeshComponent->GetNumMaterials(); ++i)
            {
                MeshComponent->SetMaterial(i, PreviewDynMaterial);
            }
        }
    }

    MettreAJourCouleurPreview(false);
}

void ATowerBase::MettreAJourCouleurPreview(bool bValide)
{
    if (PreviewDynMaterial)
    {
        const FLinearColor Couleur = bValide ? FLinearColor(0.0f, 1.0f, 0.2f, 0.45f) : FLinearColor(1.0f, 0.05f, 0.05f, 0.45f);
        PreviewDynMaterial->SetVectorParameterValue(FName("Color"), Couleur);
    }
}

void ATowerBase::ConfirmerPlacement()
{
    bEnModePreview = false;

    // Rétablit les matériaux d'origine
    if (MeshComponent)
    {
        for (int32 i = 0; i < OriginalMaterials.Num(); ++i)
        {
            MeshComponent->SetMaterial(i, OriginalMaterials[i]);
        }
    }

    AfficherIndicateurPortee(false);

    // Rétablit les collisions normales
    if (RangeCollision) RangeCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    if (SelectionCollision) SelectionCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

    bPeutAttaquer = true;
    SetActorTickEnabled(true);
}