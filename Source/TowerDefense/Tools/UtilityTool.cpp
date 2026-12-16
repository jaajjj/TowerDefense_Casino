#include "UtilityTool.h"
#include "TowerDefense/Tower/TowerBase.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

void UUtilityTool::DessinerPorteeDesTours(const UObject* WorldContextObject, float Duree, FLinearColor Couleur, float Epaisseur)
{
	if (!WorldContextObject) return;
	UWorld* World = WorldContextObject->GetWorld();
	if (!World) return;

	TArray<AActor*> ToursPosees;
	UGameplayStatics::GetAllActorsOfClass(World, ATowerBase::StaticClass(), ToursPosees);

	for (AActor* Actor : ToursPosees)
	{
		ATowerBase* Tour = Cast<ATowerBase>(Actor);
		if (!Tour) continue;

		// Multiplie la portée brute par le Scale réel de la tour dans le niveau
		const float EchelleTour = Tour->GetActorScale3D().X;
		const float PorteeMondeReelle = Tour->GetCurrentRange() * EchelleTour;

		if (PorteeMondeReelle <= 0.0f) continue;

		const FVector PositionSol = Tour->GetActorLocation();

		DrawDebugCylinder(
			World,
			PositionSol + FVector(0.0f, 0.0f, -5.0f),
			PositionSol + FVector(0.0f, 0.0f, 15.0f),
			PorteeMondeReelle,                        // Rayon ajusté à l'échelle du monde
			32,
			Couleur.ToFColor(true),
			false,
			Duree,
			0,
			Epaisseur
		);
	}
}

void UUtilityTool::EffacerDebugPortee(const UObject* WorldContextObject)
{
	if (!WorldContextObject) return;
	if (UWorld* World = WorldContextObject->GetWorld())
	{
		FlushPersistentDebugLines(World);
	}
}