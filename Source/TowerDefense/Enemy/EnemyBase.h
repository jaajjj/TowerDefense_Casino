#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyBase.generated.h"

class UEnemyDataAsset;
class UWidgetComponent;
class USoundBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyDeathSignature, AEnemyBase*, DeadEnemy);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnemyReachedGoalSignature, AEnemyBase*, ReachedEnemy, int32, Damage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnemyHealthChangedSignature, float, CurrentHP, float, MaxHP);

UCLASS(Abstract)
class TOWERDEFENSE_API AEnemyBase : public ACharacter
{
	GENERATED_BODY()

public:
	AEnemyBase();
	void LancerVersObjectif(AActor* InGoalActor);

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
							 AController* EventInstigator, AActor* DamageCauser) override;

	UPROPERTY(BlueprintAssignable, Category = "Ennemi|Événements")
	FOnEnemyDeathSignature OnEnemyDeath;

	UPROPERTY(BlueprintAssignable, Category = "Ennemi|Événements")
	FOnEnemyReachedGoalSignature OnEnemyReachedGoal;
	
	UPROPERTY(BlueprintAssignable, Category = "Ennemi|Événements")
	FOnEnemyHealthChangedSignature OnHealthChanged;

	UFUNCTION(BlueprintPure, Category = "Ennemi|Stats")
	float GetCurrentHealth() const { return CurrentHealth; }
	
	UFUNCTION(BlueprintPure, Category = "Ennemi|Stats")
	float GetMaxHealth() const;

	UFUNCTION(BlueprintPure, Category = "Ennemi|Stats")
	int32 GetGoldReward() const;
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Ennemi|Événements")
	void BP_OnEnemyDeath();
	
	void ArriverAuGoal();

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Configuration")
	TObjectPtr<UEnemyDataAsset> EnemyData;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UWidgetComponent> HealthBarComponent;
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "État")
	float CurrentHealth = 100.0f;
	UPROPERTY(Transient)
	TObjectPtr<AActor> GoalActor;
	bool bIsDead = false;
	void Mourir();
};