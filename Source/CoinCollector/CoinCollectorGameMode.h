#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CoinCollectorGameMode.generated.h"

class ACoinPickup;
class UCoinCollectorHUDWidget;

/**
 * Tracks score, counts coins in the level, and decides when the player has won.
 */
UCLASS()
class COINCOLLECTOR_API ACoinCollectorGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ACoinCollectorGameMode();

    virtual void BeginPlay() override;

    void RegisterCoin();
    void HandleCoinCollected(ACoinPickup* CollectedCoin);

    int32 GetCurrentScore() const { return CurrentScore; }
    int32 GetTotalCoins() const { return TotalCoins; }
    bool HasPlayerWon() const { return bPlayerWon; }

protected:
    /**
     * UI class shown at runtime. Defaults to the C++ widget in this project.
     */
    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UCoinCollectorHUDWidget> HUDWidgetClass;

private:
    void UpdateHUD();
    void CheckWinCondition();

    UPROPERTY()
    TObjectPtr<UCoinCollectorHUDWidget> HUDWidget;

    int32 CurrentScore = 0;
    int32 TotalCoins = 0;
    bool bPlayerWon = false;
};
