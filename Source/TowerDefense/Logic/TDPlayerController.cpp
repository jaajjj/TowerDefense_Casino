#include "TDPlayerController.h"
#include "../Tower/TowerBase.h"
#include "GameMode_TD.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"

ATDPlayerController::ATDPlayerController()
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	PrimaryActorTick.bCanEverTick = true;
}

void ATDPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (InputComponent)
	{
		//bConsumeInput = false permet de ne pas casser le système de clic standard sur les acteurs
		auto& LeftBind = InputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &ATDPlayerController::OnLeftClickPressed);
		LeftBind.bConsumeInput = false;

		auto& RightBind = InputComponent->BindKey(EKeys::RightMouseButton, IE_Pressed, this, &ATDPlayerController::OnRightClickPressed);
		RightBind.bConsumeInput = false;
	}
}

void ATDPlayerController::SetSelectedTower(ATowerBase* NewSelectedTower)
{
	//j'appuie sur le vide
	if (!IsValid(NewSelectedTower))
	{
		NewSelectedTower = nullptr;
	}
	
	//je selec la même tour pour la déselectionner
	if (SelectedTower == NewSelectedTower)
	{
		NewSelectedTower = nullptr;
	}

	if (IsValid(SelectedTower))
	{
		SelectedTower->AfficherIndicateurPortee(false);
	}
	
	//udate la nouvelle selected
	SelectedTower = NewSelectedTower;
	
	if (IsValid(SelectedTower))
	{
		SelectedTower->AfficherIndicateurPortee(true);
	}

	OnSelectedTowerChanged.Broadcast(SelectedTower);
}

//gestion de la preview 
void ATDPlayerController::CommencerPlacement(TSubclassOf<ATowerBase> TowerClass, int32 Cout)
{
    if (!TowerClass || !GetWorld()) return;

    AnnulerPlacement(false);
    SetSelectedTower(nullptr);

    PendingCost = Cout;
    bIsPlacing = true;
    bPlacementValide = false;

    FVector StartLocation(0.0f, 0.0f, GroundZ);
    CalculerPositionCurseurSurSol(StartLocation);

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    ActivePreviewTower = GetWorld()->SpawnActor<ATowerBase>(TowerClass, StartLocation, FRotator::ZeroRotator, SpawnParams);
    if (ActivePreviewTower)
    {
        ActivePreviewTower->ActiverModePreview(PreviewGhostMaterial);
    }
}

void ATDPlayerController::PlayerTick(float DeltaTime)
{
    Super::PlayerTick(DeltaTime);

    if (bIsPlacing && IsValid(ActivePreviewTower))
    {
        FVector PositionSol;
        if (CalculerPositionCurseurSurSol(PositionSol))
        {
            bPlacementValide = VerifierEmplacementValide(PositionSol);
            ActivePreviewTower->MettreAJourCouleurPreview(bPlacementValide);
        }
    }
}

bool ATDPlayerController::CalculerPositionCurseurSurSol(FVector& OutPosition) const
{
    FVector RayonOrigine, RayonDirection;
    if (!DeprojectMousePositionToWorld(RayonOrigine, RayonDirection)) return false;
    if (FMath::IsNearlyZero(RayonDirection.Z)) return false;

    const float t = (GroundZ - RayonOrigine.Z) / RayonDirection.Z;
    if (t <= 0.0f) return false;

    FVector Intersection = RayonOrigine + (RayonDirection * t);

    // Snap sur le pas de 10 unités
    Intersection.X = FMath::GridSnap(Intersection.X, GridSnapSize);
    Intersection.Y = FMath::GridSnap(Intersection.Y, GridSnapSize);
    Intersection.Z = GroundZ;

    OutPosition = Intersection;
    return true;
}

bool ATDPlayerController::VerifierEmplacementValide(const FVector& Emplacement)
{
    if (!ActivePreviewTower || !ActivePreviewTower->FootprintBox) return false;

    ActivePreviewTower->SetActorLocation(Emplacement);

    TArray<UPrimitiveComponent*> Overlaps;
    ActivePreviewTower->FootprintBox->GetOverlappingComponents(Overlaps);

    for (UPrimitiveComponent* Comp : Overlaps)
    {
        if (!Comp) continue;

        AActor* OwnerActor = Comp->GetOwner();
        if (!OwnerActor || OwnerActor == ActivePreviewTower) continue;

        // 1. Bloque si on touche une autre tour
        if (OwnerActor->IsA<ATowerBase>())
        {
            return false;
        }

        // 2. Bloque si on touche les obstacles de BP_Map (en ignorant la zone de clic au sol)
        if (OwnerActor->GetName().Contains(TEXT("BP_Map")))
        {
            if (Comp->GetName().Contains(TEXT("selectedNullCollision")))
            {
                continue;
            }
            return false;
        }

        // 3. Bloque si on touche un tracé de chemin
        if (OwnerActor->GetName().Contains(TEXT("Chemin")))
        {
            return false;
        }
    }

    return true;
}

void ATDPlayerController::OnLeftClickPressed()
{
    if (bIsPlacing)
    {
        ConfirmerPlacement();
    }
}

void ATDPlayerController::OnRightClickPressed()
{
    if (bIsPlacing)
    {
        AnnulerPlacement(true);
    }
}

void ATDPlayerController::ConfirmerPlacement()
{
    if (!bIsPlacing || !IsValid(ActivePreviewTower) || !bPlacementValide) return;

    AGameMode_TD* GM = Cast<AGameMode_TD>(UGameplayStatics::GetGameMode(GetWorld()));
    if (!GM || GM->GetCurrentJetons() < PendingCost) return;
    GM->DepenserJetons(PendingCost);
	if (SoundPoseTour)
	{
		UGameplayStatics::PlaySoundAtLocation(this, SoundPoseTour, ActivePreviewTower->GetActorLocation());
	}
	
    ActivePreviewTower->ConfirmerPlacement();
    ActivePreviewTower = nullptr;
    bIsPlacing = false;
    PendingCost = 0;
}

void ATDPlayerController::AnnulerPlacement(bool bReouvrirShop)
{
    if (!bIsPlacing) return;

    bIsPlacing = false;
    PendingCost = 0;

    if (IsValid(ActivePreviewTower))
    {
        ActivePreviewTower->Destroy();
        ActivePreviewTower = nullptr;
    }

    if (bReouvrirShop)
    {
        OnTowerPlacementCancelled.Broadcast();
    }
}