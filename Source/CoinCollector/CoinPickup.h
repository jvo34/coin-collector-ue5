#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CoinPickup.generated.h"

class USoundBase;
class USphereComponent;
class UStaticMeshComponent;

/**
 * Simple rotating pickup that awards one point when the player touches it.
 */
UCLASS()
class COINCOLLECTOR_API ACoinPickup : public AActor
{
    GENERATED_BODY()

public:
    ACoinPickup();

    virtual void Tick(float DeltaSeconds) override;

protected:
    virtual void BeginPlay() override;

    /**
     * Handles player overlap so the coin can disappear and report the pickup.
     */
    UFUNCTION()
    void OnOverlapBegin(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult);

    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<USphereComponent> CollisionSphere;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<UStaticMeshComponent> CoinMesh;

    /**
     * Rotation speed in degrees per second for the simple hover-free spinning effect.
     */
    UPROPERTY(EditAnywhere, Category = "Coin")
    float RotationSpeedDegrees = 90.0f;

    /**
     * Optional sound played when the player collects the coin.
     */
    UPROPERTY(EditAnywhere, Category = "Coin")
    TObjectPtr<USoundBase> CollectSound;

private:
    bool bCollected = false;
};
