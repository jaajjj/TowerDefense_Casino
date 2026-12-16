#pragma once

#include "CoreMinimal.h"
#include "TowerBase.h"
#include "TowerGumBall.generated.h"

class USceneComponent;
class UGumballTowerDataAsset;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGumBallFiredSignature);

UCLASS()
class TOWERDEFENSE_API ATowerGumBall : public ATowerBase
{
	GENERATED_BODY()

public:
	ATowerGumBall();
	UPROPERTY(BlueprintAssignable, Category = "GumBall|Événements")
	FOnGumBallFiredSignature OnGumBallFired;

protected:
	virtual void BeginPlay() override;
	virtual void ExecuterAttaque() override;

	// Point de sortie du chewing-gum (bouche de la machine)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Composants")
	TObjectPtr<USceneComponent> MuzzleLocation;

private:
	UPROPERTY(Transient)
	const UGumballTowerDataAsset* GumballData = nullptr;
};