#include "EnemyBase.h"
#include "../dataAssets/EnemyDataAsset.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/WidgetComponent.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "Kismet/GameplayStatics.h"

AEnemyBase::AEnemyBase()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.15f;

    Tags.AddUnique(FName("Enemy"));

    GetCapsuleComponent()->SetCollisionObjectType(ECC_Pawn);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 600.0f, 0.0f);
    
    HealthBarComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarComponent"));
    HealthBarComponent->SetupAttachment(RootComponent);
    HealthBarComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 50.0f));
    
    HealthBarComponent->SetWidgetSpace(EWidgetSpace::Screen);
    HealthBarComponent->SetDrawSize(FVector2D(90.0f, 12.0f));
    HealthBarComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AEnemyBase::BeginPlay()
{
    Super::BeginPlay();
    //data
    if (EnemyData)
    {
        CurrentHealth = EnemyData->MaxHealth;
        GetCharacterMovement()->MaxWalkSpeed = EnemyData->MoveSpeed;
    }
    OnHealthChanged.Broadcast(CurrentHealth, GetMaxHealth());
}

void AEnemyBase::LancerVersObjectif(AActor* InGoalActor)
{
    GoalActor = InGoalActor;
    if (IsValid(GoalActor))
    {
        UAIBlueprintHelperLibrary::SimpleMoveToActor(GetController(), GoalActor);
    }
}

float AEnemyBase::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
                             AController* EventInstigator, AActor* DamageCauser)
{
    if (bIsDead) return 0.0f;

    const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    const float MaxHP = GetMaxHealth();
    CurrentHealth = FMath::Clamp(CurrentHealth - ActualDamage, 0.0f, MaxHP);

    OnHealthChanged.Broadcast(CurrentHealth, MaxHP);

    if (CurrentHealth <= 0.0f)
    {
        Mourir();
    }

    return ActualDamage;
}

float AEnemyBase::GetMaxHealth() const
{
    return EnemyData ? EnemyData->MaxHealth : 100.0f;
}

void AEnemyBase::Mourir()
{
    if (bIsDead) return;
    bIsDead = true;
    if (EnemyData && EnemyData->SoundMort)
    {
        UGameplayStatics::PlaySoundAtLocation(this, EnemyData->SoundMort, GetActorLocation());
    }

    if (HealthBarComponent)
    {
        HealthBarComponent->SetVisibility(false);
    }

    OnEnemyDeath.Broadcast(this);
    Tags.Remove(FName("Enemy"));

    GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GetCharacterMovement()->StopMovementImmediately();
    GetCharacterMovement()->DisableMovement();

    BP_OnEnemyDeath();
}

void AEnemyBase::ArriverAuGoal()
{
    if (bIsDead) return;
    bIsDead = true;

    if (HealthBarComponent)
    {
        HealthBarComponent->SetVisibility(false);
    }

    const int32 Dmg = EnemyData ? EnemyData->BaseDamage : 1;
    OnEnemyReachedGoal.Broadcast(this, Dmg);
    Destroy();
}

int32 AEnemyBase::GetGoldReward() const
{
    return EnemyData ? EnemyData->GoldReward : 0;
}