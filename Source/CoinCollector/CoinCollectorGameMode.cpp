#include "CoinCollectorGameMode.h"

#include "CoinCollectorHUDWidget.h"
#include "CoinPickup.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

ACoinCollectorGameMode::ACoinCollectorGameMode()
{
    HUDWidgetClass = UCoinCollectorHUDWidget::StaticClass();
}

void ACoinCollectorGameMode::BeginPlay()
{
    Super::BeginPlay();

    if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0))
    {
        if (HUDWidgetClass != nullptr)
        {
            HUDWidget = CreateWidget<UCoinCollectorHUDWidget>(PlayerController, HUDWidgetClass);
            if (HUDWidget != nullptr)
            {
                HUDWidget->AddToViewport();
            }
        }
    }

    UpdateHUD();
}

void ACoinCollectorGameMode::RegisterCoin()
{
    ++TotalCoins;
    UpdateHUD();
}

void ACoinCollectorGameMode::HandleCoinCollected(ACoinPickup* CollectedCoin)
{
    if (bPlayerWon || CollectedCoin == nullptr)
    {
        return;
    }

    ++CurrentScore;
    UpdateHUD();
    CheckWinCondition();
}

void ACoinCollectorGameMode::UpdateHUD()
{
    if (HUDWidget != nullptr)
    {
        HUDWidget->UpdateScore(CurrentScore, TotalCoins);
    }
}

void ACoinCollectorGameMode::CheckWinCondition()
{
    if (!bPlayerWon && TotalCoins > 0 && CurrentScore >= TotalCoins)
    {
        bPlayerWon = true;

        if (HUDWidget != nullptr)
        {
            HUDWidget->ShowWinMessage();
        }
    }
}
