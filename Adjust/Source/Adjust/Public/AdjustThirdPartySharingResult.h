//
//  AdjustThirdPartySharingResult.h
//  Adjust SDK
//
//  Created by Uglješa Erceg (@uerceg) on 8th December 2026.
//  Copyright © 2026-Present Adjust GmbH. All rights reserved.
//

#pragma once

#include "AdjustThirdPartySharingResult.generated.h"

USTRUCT(BlueprintType)
struct FAdjustThirdPartySharingResult
{
    GENERATED_USTRUCT_BODY()

public:
    // JSON string, empty if the settings could not be read in time
    UPROPERTY(BlueprintReadOnly, Category = "Adjust")
    FString ThirdPartySharingSettingsJson;
};
