#include "CoinCollectorHUDWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"

void UCoinCollectorHUDWidget::NativeConstruct()
{
    Super::NativeConstruct();

    BuildLayout();
    UpdateScore(0, 0);

    if (WinText != nullptr)
    {
        WinText->SetVisibility(ESlateVisibility::Hidden);
    }
}

void UCoinCollectorHUDWidget::BuildLayout()
{
    if (ScoreText != nullptr && WinText != nullptr)
    {
        return;
    }

    UCanvasPanel* RootPanel = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootPanel"));
    WidgetTree->RootWidget = RootPanel;

    ScoreText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("ScoreText"));
    ScoreText->SetText(FText::FromString(TEXT("Score: 0 / 0")));
    ScoreText->SetColorAndOpacity(FSlateColor(FLinearColor::White));

    UCanvasPanelSlot* ScoreSlot = RootPanel->AddChildToCanvas(ScoreText);
    ScoreSlot->SetAutoSize(true);
    ScoreSlot->SetPosition(FVector2D(20.0f, 20.0f));

    WinText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("WinText"));
    WinText->SetText(FText::FromString(TEXT("You Win!")));
    WinText->SetColorAndOpacity(FSlateColor(FLinearColor::Yellow));
    WinText->SetJustification(ETextJustify::Center);

    UCanvasPanelSlot* WinSlot = RootPanel->AddChildToCanvas(WinText);
    WinSlot->SetAutoSize(true);
    WinSlot->SetAnchors(FAnchors(0.5f, 0.5f));
    WinSlot->SetAlignment(FVector2D(0.5f, 0.5f));
    WinSlot->SetPosition(FVector2D::ZeroVector);
}

void UCoinCollectorHUDWidget::UpdateScore(int32 CurrentScore, int32 TotalCoins)
{
    if (ScoreText != nullptr)
    {
        const FString ScoreMessage = FString::Printf(TEXT("Score: %d / %d"), CurrentScore, TotalCoins);
        ScoreText->SetText(FText::FromString(ScoreMessage));
    }
}

void UCoinCollectorHUDWidget::ShowWinMessage()
{
    if (WinText != nullptr)
    {
        WinText->SetVisibility(ESlateVisibility::Visible);
    }
}