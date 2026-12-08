//
//  AdjustTestAppGameMode.h
//  Adjust SDK
//
//  Created by Uglješa Erceg (@uerceg) on 8th December 2026.
//  Copyright © 2026-Present Adjust GmbH. All rights reserved.
//

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AdjustTestAppGameMode.generated.h"

UCLASS()
class AAdjustTestAppGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AAdjustTestAppGameMode();

    virtual void BeginPlay() override;
};
