#include "ProjectileBase.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"

AProjectileBase::AProjectileBase()
{
    PrimaryActorTick.bCanEverTick = false;

    CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
    CollisionComponent->InitSphereRadius(15.0f);
    
    CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    CollisionComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
    CollisionComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    
    CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &AProjectileBase::OnOverlapBegin);
    RootComponent = CollisionComponent;

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    MeshComponent->SetupAttachment(RootComponent);
    MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    MovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("MovementComp"));
    MovementComponent->InitialSpeed = 2000.0f;
    MovementComponent->MaxSpeed = 2000.0f;
    MovementComponent->bRotationFollowsVelocity = true;
    MovementComponent->ProjectileGravityScale = 0.0f; // Vol droit sans chute de gravité
}

void AProjectileBase::Initialiser(float InDamage, AActor* InTarget)
{
    Damage = InDamage;

    //utilise homing pour cibler
    if (IsValid(InTarget) && MovementComponent)
    {
        MovementComponent->bIsHomingProjectile = true;
        MovementComponent->HomingTargetComponent = InTarget->GetRootComponent();
        MovementComponent->HomingAccelerationMagnitude = 10000.0f;
    }
}

void AProjectileBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    //Si a déja hit, stop
    if (bHasHit) return;

    if (IsValid(OtherActor) && OtherActor != GetOwner() && OtherActor->ActorHasTag(FName("Enemy")))
    {
        bHasHit = true;
        //retire la collision
        if (CollisionComponent)
        {
            CollisionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        }
        //fait les dmg
        UGameplayStatics::ApplyDamage(
            OtherActor,
            Damage,
            GetInstigatorController(),
            this,
            UDamageType::StaticClass()
        );
        Destroy();
    }
}