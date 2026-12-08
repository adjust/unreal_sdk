//
//  SAdjustExampleScreen.h
//  Adjust SDK
//
//  Created by Uglješa Erceg (@uerceg) on 8th December 2026.
//  Copyright © 2026-Present Adjust GmbH. All rights reserved.
//

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/SOverlay.h"
#include "Brushes/SlateColorBrush.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "Styling/SlateTypes.h"

class SVerticalBox;
class STextBlock;

// the only screen of the example app: buttons that call the Adjust SDK
class SAdjustExampleScreen : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SAdjustExampleScreen) {}
    SLATE_END_ARGS()

    SAdjustExampleScreen();

    void Construct(const FArguments& InArgs);

    // reads the SDK state and updates the toggle button title
    void RefreshSdkState();

private:
    TSharedRef<SWidget> MakeIcon();
    void AddSection(const TSharedRef<SVerticalBox>& Content, const FString& Title);
    void AddButton(const TSharedRef<SVerticalBox>& Content, const FString& Title, TFunction<void()> Action, TSharedPtr<STextBlock>* OutLabel = nullptr);
    void ShowDialog(const FString& Title, const FString& Message);
    void CloseDialog();

    void TrackSimpleEvent();
    void TrackRevenueEvent();
    void TrackCallbackEvent();
    void TrackPartnerEvent();
    void GetDeviceId();
    void GetAdjustIdentifier();
    void GetAttribution();
    void ToggleSdk();
    void CheckIfSdkEnabled();
    void ToggleOfflineMode();

    TSharedPtr<SOverlay> Root;
    TSharedPtr<SWidget> Dialog;
    TSharedPtr<STextBlock> ToggleSdkLabel;
    TSharedPtr<STextBlock> OfflineModeLabel;
    bool bIsOffline = false;

    FSlateColorBrush AppBarBrush;
    FSlateColorBrush WhiteBrush;
    FSlateColorBrush DimBrush;
    FSlateRoundedBoxBrush IconBoxBrush;
    FSlateRoundedBoxBrush CardBrush;
    FButtonStyle ButtonStyle;
    FButtonStyle DialogButtonStyle;
};
