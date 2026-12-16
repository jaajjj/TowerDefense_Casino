#include "GoalActor.h"
#include "Components/BoxComponent.h"
#include "../Enemy/EnemyBase.h"

AGoalActor::AGoalActor()
{
    PrimaryActorTick.bCanEverTick = false;

    CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
    RootComponent = CollisionBox;
    
    CollisionBox->InitBoxExtent(FVector(100.0f, 100.0f, 50.0f));
    
    CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    CollisionBox->SetCollisionResponseToAllChannels(ECR_Ignore);
    CollisionBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void AGoalActor::BeginPlay()
{
    Super::BeginPlay();
    if (CollisionBox)
    {
        CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AGoalActor::OnGoalOverlap);
    }
}

void AGoalActor::OnGoalOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (AEnemyBase* Enemy = Cast<AEnemyBase>(OtherActor))
    {
        Enemy->ArriverAuGoal();
    }
}