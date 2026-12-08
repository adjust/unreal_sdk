//
//  AdjustRemoteTrigger.h
//  Adjust SDK
//
//  Created by Uglješa Erceg (@uerceg) on 8th December 2026.
//  Copyright © 2026-Present Adjust GmbH. All rights reserved.
//

#pragma once

#include "AdjustRemoteTrigger.generated.h"

USTRUCT(BlueprintType)
struct FAdjustRemoteTrigger
{
    GENERATED_USTRUCT_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category = "Adjust")
    FString Label;

    // JSON string
    UPROPERTY(BlueprintReadOnly, Category = "Adjust")
    FString Payload = TEXT("{}");
};
