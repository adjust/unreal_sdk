//
//  SAdjustTestScreen.cpp
//  Adjust SDK
//
//  Created by Uglješa Erceg (@uerceg) on 8th December 2026.
//  Copyright © 2026-Present Adjust GmbH. All rights reserved.
//

#include "SAdjustTestScreen.h"
#include "AdjustTestAppStyle.h"
#include "Widgets/SOverlay.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SSafeZone.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Text/STextBlock.h"

using namespace AdjustTestAppStyle;

SAdjustTestScreen::SAdjustTestScreen()
    : AppBarBrush(Navy())
    , WhiteBrush(White())
    , IconBoxBrush(White(0.1f), 16.0f)
    , FlaskBodyBrush(White(), 6.0f)
    , InfoBoxBrush(White(0.1f), 12.0f, White(0.2f), 1.0f)
{
}

void SAdjustTestScreen::Construct(const FArguments& InArgs)
{
    ChildSlot
    [
        SNew(SOverlay)
        + SOverlay::Slot()
        [
            SNew(SAdjustTestAppGradient)
        ]
        + SOverlay::Slot()
        [
            SNew(SVerticalBox)
            // app bar, also under the status bar and the camera cutout
            + SVerticalBox::Slot()
            .AutoHeight()
            [
                SNew(SBorder)
                .BorderImage(&AppBarBrush)
                .Padding(0.0f)
                [
                    SNew(SSafeZone)
                    .PadLeft(true)
                    .PadRight(true)
                    .PadTop(true)
                    .PadBottom(false)
                    [
                        SNew(SBox)
                        .HeightOverride(56.0f)
                        .HAlign(HAlign_Center)
                        .VAlign(VAlign_Center)
                        [
                            SNew(STextBlock)
                            .Text(FText::FromString(TEXT("Adjust Test App")))
                            .Font(Font("Bold", 20.0f))
                            .ColorAndOpacity(White())
                        ]
                    ]
                ]
            ]
            // the whole block is centered in the space below the app bar
            + SVerticalBox::Slot()
            .FillHeight(1.0f)
            [
                SNew(SSafeZone)
                .PadLeft(true)
                .PadRight(true)
                .PadTop(false)
                .PadBottom(true)
                [
                    SNew(SBox)
                    .VAlign(VAlign_Center)
                    [
                        SNew(SVerticalBox)
                        + SVerticalBox::Slot()
                        .AutoHeight()
                        .HAlign(HAlign_Center)
                        [
                            MakeIcon()
                        ]
                        + SVerticalBox::Slot()
                        .AutoHeight()
                        .HAlign(HAlign_Center)
                        .Padding(0.0f, 32.0f, 0.0f, 0.0f)
                        [
                            SNew(STextBlock)
                            .Text(FText::FromString(TEXT("Test Session")))
                            .Font(Font("Bold", 28.0f))
                            .ColorAndOpacity(White())
                        ]
                        + SVerticalBox::Slot()
                        .AutoHeight()
                        .HAlign(HAlign_Center)
                        .Padding(0.0f, 8.0f, 0.0f, 0.0f)
                        [
                            SNew(STextBlock)
                            .Text(FText::FromString(TEXT("The test session starts by itself\nwhen this app is launched")))
                            .Font(Font("Regular", 16.0f))
                            .ColorAndOpacity(White(0.8f))
                            .Justification(ETextJustify::Center)
                        ]
                        + SVerticalBox::Slot()
                        .AutoHeight()
                        .Padding(24.0f, 48.0f, 24.0f, 0.0f)
                        [
                            MakeConnectionInfo(InArgs)
                        ]
                    ]
                ]
            ]
        ]
    ];
}

// a flask on a light square
TSharedRef<SWidget> SAdjustTestScreen::MakeIcon()
{
    return SNew(SBox)
        .WidthOverride(80.0f)
        .HeightOverride(80.0f)
        [
            SNew(SOverlay)
            + SOverlay::Slot()
            [
                SNew(SImage)
                .Image(&IconBoxBrush)
            ]
            + SOverlay::Slot()
            .HAlign(HAlign_Left)
            .VAlign(VAlign_Top)
            .Padding(35.0f, 20.0f, 0.0f, 0.0f)
            [
                SNew(SBox)
                .WidthOverride(10.0f)
                .HeightOverride(18.0f)
                [
                    SNew(SImage)
                    .Image(&WhiteBrush)
                ]
            ]
            + SOverlay::Slot()
            .HAlign(HAlign_Left)
            .VAlign(VAlign_Top)
            .Padding(23.0f, 38.0f, 0.0f, 0.0f)
            [
                SNew(SBox)
                .WidthOverride(34.0f)
                .HeightOverride(22.0f)
                [
                    SNew(SImage)
                    .Image(&FlaskBodyBrush)
                ]
            ]
        ];
}

TSharedRef<SWidget> SAdjustTestScreen::MakeConnectionInfo(const FArguments& InArgs)
{
    TSharedRef<SVerticalBox> Rows = SNew(SVerticalBox)
        + SVerticalBox::Slot()
        .AutoHeight()
        [
            SNew(STextBlock)
            .Text(FText::FromString(TEXT("Connection Info")))
            .Font(Font("Bold", 14.0f))
            .ColorAndOpacity(White(0.9f))
        ];

    const TPair<FString, FString> RowData[] = {
        { TEXT("Platform:"), InArgs._Platform },
        { TEXT("Test URL:"), InArgs._TestUrl },
        { TEXT("Control URL:"), InArgs._ControlUrl }
    };
    for (const TPair<FString, FString>& Row : RowData)
    {
        Rows->AddSlot()
        .AutoHeight()
        .Padding(0.0f, 6.0f, 0.0f, 0.0f)
        [
            SNew(SHorizontalBox)
            + SHorizontalBox::Slot()
            .AutoWidth()
            [
                SNew(SBox)
                .WidthOverride(84.0f)
                [
                    SNew(STextBlock)
                    .Text(FText::FromString(Row.Key))
                    .Font(Font("Regular", 12.0f))
                    .ColorAndOpacity(White(0.6f))
                ]
            ]
            + SHorizontalBox::Slot()
            .FillWidth(1.0f)
            [
                SNew(STextBlock)
                .Text(FText::FromString(Row.Value))
                .Font(Font("Mono", 12.0f))
                .ColorAndOpacity(White(0.8f))
            ]
        ];
    }

    return SNew(SBorder)
        .BorderImage(&InfoBoxBrush)
        .Padding(16.0f)
        [
            Rows
        ];
}
