//
//  SAdjustTestScreen.h
//  Adjust SDK
//
//  Created by Uglješa Erceg (@uerceg) on 8th December 2026.
//  Copyright © 2026-Present Adjust GmbH. All rights reserved.
//

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"
#include "Brushes/SlateColorBrush.h"
#include "Brushes/SlateRoundedBoxBrush.h"

// the only screen of the test app: what it is and where it connects to
class SAdjustTestScreen : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SAdjustTestScreen) {}
        SLATE_ARGUMENT(FString, Platform)
        SLATE_ARGUMENT(FString, TestUrl)
        SLATE_ARGUMENT(FString, ControlUrl)
    SLATE_END_ARGS()

    SAdjustTestScreen();

    void Construct(const FArguments& InArgs);

private:
    TSharedRef<SWidget> MakeIcon();
    TSharedRef<SWidget> MakeConnectionInfo(const FArguments& InArgs);

    FSlateColorBrush AppBarBrush;
    FSlateColorBrush WhiteBrush;
    FSlateRoundedBoxBrush IconBoxBrush;
    FSlateRoundedBoxBrush FlaskBodyBrush;
    FSlateRoundedBoxBrush InfoBoxBrush;
};
