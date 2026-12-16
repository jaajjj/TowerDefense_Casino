#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "UtilityTool.generated.h"

UCLASS()
class TOWERDEFENSE_API UUtilityTool : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Casino|Debug")
	static void DessinerPorteeDesTours(
		const UObject* WorldContextObject, 
		float Duree = 10.0f, 
		FLinearColor Couleur = FLinearColor::Green, 
		float Epaisseur = 3.0f
	);
	
	UFUNCTION(BlueprintCallable, Category = "Casino|Debug")
	static void EffacerDebugPortee(const UObject* WorldContextObject);
};