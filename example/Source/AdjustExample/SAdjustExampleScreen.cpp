//
//  SAdjustExampleScreen.cpp
//  Adjust SDK
//
//  Created by Uglješa Erceg (@uerceg) on 8th December 2026.
//  Copyright © 2026-Present Adjust GmbH. All rights reserved.
//

#include "SAdjustExampleScreen.h"
#include "AdjustExampleStyle.h"
#include "Adjust.h"
#include "AdjustEvent.h"
#include "AdjustAttribution.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SSafeZone.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Text/STextBlock.h"

using namespace AdjustExampleStyle;

SAdjustExampleScreen::SAdjustExampleScreen()
    : AppBarBrush(Navy())
    , WhiteBrush(White())
    , DimBrush(FLinearColor(0.0f, 0.0f, 0.0f, 0.6f))
    , IconBoxBrush(White(0.1f), 16.0f)
    , CardBrush(White(), 16.0f)
{
    ButtonStyle = FButtonStyle()
        .SetNormal(FSlateRoundedBoxBrush(White(), 28.0f))
        .SetHovered(FSlateRoundedBoxBrush(White(), 28.0f))
        .SetPressed(FSlateRoundedBoxBrush(White(0.85f), 28.0f))
        .SetNormalPadding(FMargin(0.0f))
        .SetPressedPadding(FMargin(0.0f));
    DialogButtonStyle = FButtonStyle()
        .SetNormal(FSlateNoResource())
        .SetHovered(FSlateNoResource())
        .SetPressed(FSlateNoResource())
        .SetNormalPadding(FMargin(0.0f))
        .SetPressedPadding(FMargin(0.0f));
}

void SAdjustExampleScreen::Construct(const FArguments& InArgs)
{
    TSharedRef<SVerticalBox> Content = SNew(SVerticalBox);

    Content->AddSlot()
    .AutoHeight()
    .HAlign(HAlign_Center)
    .Padding(0.0f, 20.0f, 0.0f, 0.0f)
    [
        MakeIcon()
    ];
    Content->AddSlot()
    .AutoHeight()
    .HAlign(HAlign_Center)
    .Padding(0.0f, 16.0f, 0.0f, 0.0f)
    [
        SNew(STextBlock)
        .Text(FText::FromString(TEXT("Adjust SDK Demo")))
        .Font(Font("Bold", 28.0f))
        .ColorAndOpacity(White())
    ];
    Content->AddSlot()
    .AutoHeight()
    .Padding(20.0f, 8.0f, 20.0f, 0.0f)
    [
        SNew(STextBlock)
        .Text(FText::FromString(TEXT("Explore the full functionality of the Adjust SDK with this example application")))
        .Font(Font("Regular", 16.0f))
        .ColorAndOpacity(White(0.8f))
        .Justification(ETextJustify::Center)
        .AutoWrapText(true)
    ];

    AddSection(Content, TEXT("Event Tracking"));
    AddButton(Content, TEXT("Track Simple Event"), [this]() { TrackSimpleEvent(); });
    AddButton(Content, TEXT("Track Revenue Event"), [this]() { TrackRevenueEvent(); });
    AddButton(Content, TEXT("Track Callback Event"), [this]() { TrackCallbackEvent(); });
    AddButton(Content, TEXT("Track Partner Event"), [this]() { TrackPartnerEvent(); });

    AddSection(Content, TEXT("Device Information"));
#if PLATFORM_ANDROID
    AddButton(Content, TEXT("Get Google AdId"), [this]() { GetDeviceId(); });
#else
    AddButton(Content, TEXT("Get IDFA"), [this]() { GetDeviceId(); });
#endif
    AddButton(Content, TEXT("Get Adjust Identifier"), [this]() { GetAdjustIdentifier(); });
    AddButton(Content, TEXT("Get Attribution"), [this]() { GetAttribution(); });

    AddSection(Content, TEXT("SDK Control"));
    AddButton(Content, TEXT("Toggle SDK"), [this]() { ToggleSdk(); }, &ToggleSdkLabel);
    AddButton(Content, TEXT("Is Enabled?"), [this]() { CheckIfSdkEnabled(); });
    AddButton(Content, TEXT("Enable Offline Mode"), [this]() { ToggleOfflineMode(); }, &OfflineModeLabel);

    // room below the last button
    Content->AddSlot()
    .AutoHeight()
    [
        SNew(SBox)
        .HeightOverride(20.0f)
    ];

    ChildSlot
    [
        SAssignNew(Root, SOverlay)
        + SOverlay::Slot()
        [
            SNew(SAdjustExampleGradient)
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
                            .Text(FText::FromString(TEXT("Adjust Example")))
                            .Font(Font("Bold", 20.0f))
                            .ColorAndOpacity(White())
                        ]
                    ]
                ]
            ]
            + SVerticalBox::Slot()
            .FillHeight(1.0f)
            [
                SNew(SSafeZone)
                .PadLeft(true)
                .PadRight(true)
                .PadTop(false)
                .PadBottom(true)
                [
                    SNew(SScrollBox)
                    .ScrollBarVisibility(EVisibility::Collapsed)
                    + SScrollBox::Slot()
                    [
                        Content
                    ]
                ]
            ]
        ]
    ];
}

void SAdjustExampleScreen::RefreshSdkState()
{
    TWeakPtr<SAdjustExampleScreen> WeakThis = StaticCastSharedRef<SAdjustExampleScreen>(AsShared());
    UAdjust::IsEnabled([WeakThis](bool bIsEnabled) {
        if (TSharedPtr<SAdjustExampleScreen> This = WeakThis.Pin())
        {
            This->ToggleSdkLabel->SetText(FText::FromString(bIsEnabled ? TEXT("Disable SDK") : TEXT("Enable SDK")));
        }
    });
}

// a bar chart on a light square
TSharedRef<SWidget> SAdjustExampleScreen::MakeIcon()
{
    TSharedRef<SOverlay> Icon = SNew(SOverlay)
        + SOverlay::Slot()
        [
            SNew(SImage)
            .Image(&IconBoxBrush)
        ];

    const FVector2f Bars[] = { { 24.0f, 16.0f }, { 36.0f, 28.0f }, { 48.0f, 36.0f } };
    for (const FVector2f& Bar : Bars)
    {
        Icon->AddSlot()
        .HAlign(HAlign_Left)
        .VAlign(VAlign_Top)
        .Padding(Bar.X, 58.0f - Bar.Y, 0.0f, 0.0f)
        [
            SNew(SBox)
            .WidthOverride(8.0f)
            .HeightOverride(Bar.Y)
            [
                SNew(SImage)
                .Image(&WhiteBrush)
            ]
        ];
    }

    return SNew(SBox)
        .WidthOverride(80.0f)
        .HeightOverride(80.0f)
        [
            Icon
        ];
}

void SAdjustExampleScreen::AddSection(const TSharedRef<SVerticalBox>& Content, const FString& Title)
{
    Content->AddSlot()
    .AutoHeight()
    .Padding(20.0f, 32.0f, 20.0f, 0.0f)
    [
        SNew(STextBlock)
        .Text(FText::FromString(Title))
        .Font(Font("Bold", 20.0f))
        .ColorAndOpacity(White())
    ];
}

void SAdjustExampleScreen::AddButton(const TSharedRef<SVerticalBox>& Content, const FString& Title, TFunction<void()> Action, TSharedPtr<STextBlock>* OutLabel)
{
    TSharedPtr<STextBlock> Label;
    Content->AddSlot()
    .AutoHeight()
    .Padding(20.0f, 12.0f, 20.0f, 0.0f)
    [
        SNew(SBox)
        .HeightOverride(56.0f)
        [
            // a precise tap, so the screen still scrolls when a drag starts on a button
            SNew(SButton)
            .ButtonStyle(&ButtonStyle)
            .TouchMethod(EButtonTouchMethod::PreciseTap)
            .IsFocusable(false)
            .ContentPadding(0.0f)
            .HAlign(HAlign_Center)
            .VAlign(VAlign_Center)
            .OnClicked_Lambda([Action]() {
                Action();
                return FReply::Handled();
            })
            [
                SAssignNew(Label, STextBlock)
                .Text(FText::FromString(Title))
                .Font(Font("Bold", 16.0f))
                .ColorAndOpacity(Navy())
            ]
        ]
    ];
    if (OutLabel != nullptr)
    {
        *OutLabel = Label;
    }
}

void SAdjustExampleScreen::ShowDialog(const FString& Title, const FString& Message)
{
    UE_LOG(LogTemp, Log, TEXT("[AdjustExample]: %s - %s"), *Title, *Message);

    CloseDialog();

    // any tap closes the dialog, and nothing below it gets the tap
    SAssignNew(Dialog, SButton)
    .ButtonStyle(&DialogButtonStyle)
    .IsFocusable(false)
    .ContentPadding(0.0f)
    .OnClicked_Lambda([this]() {
        CloseDialog();
        return FReply::Handled();
    })
    [
        SNew(SBorder)
        .BorderImage(&DimBrush)
        .Padding(0.0f)
        [
            SNew(SSafeZone)
            [
                SNew(SBox)
                .VAlign(VAlign_Center)
                .Padding(32.0f, 0.0f)
                [
                    SNew(SBorder)
                    .BorderImage(&CardBrush)
                    .Padding(FMargin(24.0f, 24.0f, 24.0f, 20.0f))
                    [
                        SNew(SVerticalBox)
                        + SVerticalBox::Slot()
                        .AutoHeight()
                        [
                            SNew(STextBlock)
                            .Text(FText::FromString(Title))
                            .Font(Font("Bold", 18.0f))
                            .ColorAndOpacity(Navy())
                            .AutoWrapText(true)
                        ]
                        + SVerticalBox::Slot()
                        .AutoHeight()
                        .Padding(0.0f, 12.0f, 0.0f, 0.0f)
                        [
                            SNew(STextBlock)
                            .Text(FText::FromString(Message))
                            .Font(Font("Regular", 15.0f))
                            .ColorAndOpacity(FLinearColor(Navy().R, Navy().G, Navy().B, 0.8f))
                            .AutoWrapText(true)
                        ]
                        + SVerticalBox::Slot()
                        .AutoHeight()
                        .HAlign(HAlign_Right)
                        .Padding(0.0f, 24.0f, 0.0f, 0.0f)
                        [
                            SNew(STextBlock)
                            .Text(FText::FromString(TEXT("OK")))
                            .Font(Font("Bold", 16.0f))
                            .ColorAndOpacity(Navy())
                        ]
                    ]
                ]
            ]
        ]
    ];

    Root->AddSlot()
    [
        Dialog.ToSharedRef()
    ];
}

void SAdjustExampleScreen::CloseDialog()
{
    if (Dialog.IsValid())
    {
        Root->RemoveSlot(Dialog.ToSharedRef());
        Dialog.Reset();
    }
}

void SAdjustExampleScreen::TrackSimpleEvent()
{
    FAdjustEvent Event;
    Event.EventToken = TEXT("g3mfiw");
    UAdjust::TrackEvent(Event);
}

void SAdjustExampleScreen::TrackRevenueEvent()
{
    FAdjustEvent Event;
    Event.EventToken = TEXT("a4fd35");
    Event.Revenue = 10.0;
    Event.Currency = TEXT("EUR");
    Event.TransactionId = TEXT("DummyTransactionId");
    UAdjust::TrackEvent(Event);
}

void SAdjustExampleScreen::TrackCallbackEvent()
{
    FAdjustEvent Event;
    Event.EventToken = TEXT("34vgg9");
    Event.CallbackParameters.Add(TEXT("DUMMY_KEY_1"), TEXT("DUMMY_VALUE_1"));
    Event.CallbackParameters.Add(TEXT("DUMMY_KEY_2"), TEXT("DUMMY_VALUE_2"));
    UAdjust::TrackEvent(Event);
}

void SAdjustExampleScreen::TrackPartnerEvent()
{
    FAdjustEvent Event;
    Event.EventToken = TEXT("w788qs");
    Event.PartnerParameters.Add(TEXT("DUMMY_KEY_1"), TEXT("DUMMY_VALUE_1"));
    Event.PartnerParameters.Add(TEXT("DUMMY_KEY_2"), TEXT("DUMMY_VALUE_2"));
    UAdjust::TrackEvent(Event);
}

void SAdjustExampleScreen::GetDeviceId()
{
    TWeakPtr<SAdjustExampleScreen> WeakThis = StaticCastSharedRef<SAdjustExampleScreen>(AsShared());
#if PLATFORM_ANDROID
    UAdjust::GetGoogleAdId([WeakThis](const FString& GoogleAdId) {
        if (TSharedPtr<SAdjustExampleScreen> This = WeakThis.Pin())
        {
            This->ShowDialog(TEXT("Google Advertising ID"), TEXT("Received Google Advertising Id:\n") + GoogleAdId);
        }
    });
#elif PLATFORM_IOS
    UAdjust::GetIdfa([WeakThis](const FString& Idfa) {
        if (TSharedPtr<SAdjustExampleScreen> This = WeakThis.Pin())
        {
            This->ShowDialog(TEXT("IDFA"), TEXT("Received IDFA:\n") + Idfa);
        }
    });
#endif
}

void SAdjustExampleScreen::GetAdjustIdentifier()
{
    TWeakPtr<SAdjustExampleScreen> WeakThis = StaticCastSharedRef<SAdjustExampleScreen>(AsShared());
    UAdjust::GetAdid([WeakThis](const FString& Adid) {
        if (TSharedPtr<SAdjustExampleScreen> This = WeakThis.Pin())
        {
            This->ShowDialog(TEXT("Adjust Identifier"), TEXT("Received Adjust identifier:\n") + Adid);
        }
    });
}

void SAdjustExampleScreen::GetAttribution()
{
    TWeakPtr<SAdjustExampleScreen> WeakThis = StaticCastSharedRef<SAdjustExampleScreen>(AsShared());
    UAdjust::GetAttribution([WeakThis](const FAdjustAttribution& Attribution) {
        if (TSharedPtr<SAdjustExampleScreen> This = WeakThis.Pin())
        {
            const FString Message = TEXT("Tracker token: ") + Attribution.TrackerToken
                + TEXT("\nTracker name: ") + Attribution.TrackerName
                + TEXT("\nCampaign: ") + Attribution.Campaign
                + TEXT("\nNetwork: ") + Attribution.Network
                + TEXT("\nCreative: ") + Attribution.Creative
                + TEXT("\nAdgroup: ") + Attribution.Adgroup
                + TEXT("\nClick label: ") + Attribution.ClickLabel
                + TEXT("\nCost type: ") + Attribution.CostType
                + TEXT("\nCost currency: ") + Attribution.CostCurrency;
            This->ShowDialog(TEXT("Attribution"), Message);
        }
    });
}

void SAdjustExampleScreen::ToggleSdk()
{
    TWeakPtr<SAdjustExampleScreen> WeakThis = StaticCastSharedRef<SAdjustExampleScreen>(AsShared());
    UAdjust::IsEnabled([WeakThis](bool bIsEnabled) {
        TSharedPtr<SAdjustExampleScreen> This = WeakThis.Pin();
        if (!This.IsValid())
        {
            return;
        }
        if (bIsEnabled)
        {
            UAdjust::Disable();
            This->ToggleSdkLabel->SetText(FText::FromString(TEXT("Enable SDK")));
            This->ShowDialog(TEXT("SDK State"), TEXT("Adjust SDK has been disabled"));
        }
        else
        {
            UAdjust::Enable();
            This->ToggleSdkLabel->SetText(FText::FromString(TEXT("Disable SDK")));
            This->ShowDialog(TEXT("SDK State"), TEXT("Adjust SDK has been enabled"));
        }
    });
}

void SAdjustExampleScreen::CheckIfSdkEnabled()
{
    TWeakPtr<SAdjustExampleScreen> WeakThis = StaticCastSharedRef<SAdjustExampleScreen>(AsShared());
    UAdjust::IsEnabled([WeakThis](bool bIsEnabled) {
        if (TSharedPtr<SAdjustExampleScreen> This = WeakThis.Pin())
        {
            This->ShowDialog(TEXT("SDK Enabled?"), FString(TEXT("Adjust is enabled = ")) + (bIsEnabled ? TEXT("true") : TEXT("false")));
        }
    });
}

void SAdjustExampleScreen::ToggleOfflineMode()
{
    if (bIsOffline)
    {
        UAdjust::SwitchBackToOnlineMode();
    }
    else
    {
        UAdjust::SwitchToOfflineMode();
    }
    bIsOffline = !bIsOffline;
    OfflineModeLabel->SetText(FText::FromString(bIsOffline ? TEXT("Disable Offline Mode") : TEXT("Enable Offline Mode")));
}
