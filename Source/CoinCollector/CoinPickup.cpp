#include "CoinPickup.h"

#include "CoinCollectorGameMode.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

ACoinPickup::ACoinPickup()
{
    PrimaryActorTick.bCanEverTick = true;

    CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
    SetRootComponent(CollisionSphere);
    CollisionSphere->InitSphereRadius(55.0f);
    CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    CollisionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
    CollisionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    CollisionSphere->SetGenerateOverlapEvents(true);

    CoinMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CoinMesh"));
    CoinMesh->SetupAttachment(CollisionSphere);
    CoinMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    CoinMesh->SetRelativeScale3D(FVector(0.45f, 0.45f, 0.15f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> DefaultCoinMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (DefaultCoinMesh.Succeeded())
    {
        CoinMesh->SetStaticMesh(DefaultCoinMesh.Object);
    }

    CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &ACoinPickup::OnOverlapBegin);
}

void ACoinPickup::BeginPlay()
{
    Super::BeginPlay();

    if (ACoinCollectorGameMode* GameMode = Cast<ACoinCollectorGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        GameMode->RegisterCoin();
    }
}

void ACoinPickup::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    AddActorLocalRotation(FRotator(0.0f, RotationSpeedDegrees * DeltaSeconds, 0.0f));
}

void ACoinPickup::OnOverlapBegin(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (bCollected || OtherActor == nullptr || !OtherActor->IsA(ACharacter::StaticClass()))
    {
        return;
    }

    bCollected = true;

    if (CollectSound != nullptr)
    {
        UGameplayStatics::PlaySoundAtLocation(this, CollectSound, GetActorLocation());
    }

    if (ACoinCollectorGameMode* GameMode = Cast<ACoinCollectorGameMode>(UGameplayStatics::GetGameMode(this)))
    {
        GameMode->HandleCoinCollected(this);
    }

    Destroy();
}
