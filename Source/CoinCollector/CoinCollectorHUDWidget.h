#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CoinCollectorHUDWidget.generated.h"

class UCanvasPanel;
class UTextBlock;

/**
 * Lightweight HUD widget built entirely in C++ so the project works without extra UI assets.
 */
UCLASS()
class COINCOLLECTOR_API UCoinCollectorHUDWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    virtual void NativeConstruct() override;

    void UpdateScore(int32 CurrentScore, int32 TotalCoins);
    void ShowWinMessage();

private:
    void BuildLayout();

    UPROPERTY()
    TObjectPtr<UTextBlock> ScoreText;

    UPROPERTY()
    TObjectPtr<UTextBlock> WinText;
};
