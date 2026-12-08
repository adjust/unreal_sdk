//
//  AdjustExampleStyle.h
//  Adjust SDK
//
//  Created by Uglješa Erceg (@uerceg) on 8th December 2026.
//  Copyright © 2026-Present Adjust GmbH. All rights reserved.
//

#pragma once

#include "CoreMinimal.h"
#include "Styling/CoreStyle.h"
#include "Widgets/SLeafWidget.h"
#include "Rendering/DrawElements.h"

// Adjust brand colors: navy #1B2951, navy light #2A3A5C
namespace AdjustExampleStyle
{
    inline FLinearColor Navy() { return FLinearColor::FromSRGBColor(FColor(0x1B, 0x29, 0x51)); }
    inline FLinearColor NavyLight() { return FLinearColor::FromSRGBColor(FColor(0x2A, 0x3A, 0x5C)); }
    inline FLinearColor White(float Alpha = 1.0f) { return FLinearColor(1.0f, 1.0f, 1.0f, Alpha); }

    // sizes are given in screen units, like everything else on the screen
    inline FSlateFontInfo Font(const FName& Typeface, float Size)
    {
        return FCoreStyle::GetDefaultFontStyle(Typeface, FMath::RoundToInt(Size * 0.75f));
    }
}

// navy background that gets lighter towards the bottom
class SAdjustExampleGradient : public SLeafWidget
{
public:
    SLATE_BEGIN_ARGS(SAdjustExampleGradient) {}
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs) {}

    virtual FVector2D ComputeDesiredSize(float LayoutScaleMultiplier) const override
    {
        return FVector2D::ZeroVector;
    }

    virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
                          FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle,
                          bool bParentEnabled) const override
    {
        TArray<FSlateGradientStop> GradientStops;
        GradientStops.Add(FSlateGradientStop(FVector2D(0.0f, 0.0f), AdjustExampleStyle::Navy()));
        GradientStops.Add(FSlateGradientStop(FVector2D(AllottedGeometry.GetLocalSize()), AdjustExampleStyle::NavyLight()));
        FSlateDrawElement::MakeGradient(OutDrawElements, LayerId, AllottedGeometry.ToPaintGeometry(), GradientStops, Orient_Horizontal);
        return LayerId;
    }
};
