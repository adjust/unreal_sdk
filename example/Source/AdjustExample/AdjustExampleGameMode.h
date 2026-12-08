//
//  AdjustExampleGameMode.h
//  Adjust SDK
//
//  Created by Uglješa Erceg (@uerceg) on 8th December 2026.
//  Copyright © 2026-Present Adjust GmbH. All rights reserved.
//

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AdjustDelegates.h"
#include "AdjustExampleGameMode.generated.h"

UCLASS()
class AAdjustExampleGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AAdjustExampleGameMode();

    virtual void BeginPlay() override;

private:
    void InitAdjust();

    UFUNCTION()
    void OnAttributionChanged(const FAdjustAttribution& Attribution);

    UFUNCTION()
    void OnSessionSuccess(const FAdjustSessionSuccess& SessionSuccess);

    UFUNCTION()
    void OnSessionFailure(const FAdjustSessionFailure& SessionFailure);

    UFUNCTION()
    void OnEventSuccess(const FAdjustEventSuccess& EventSuccess);

    UFUNCTION()
    void OnEventFailure(const FAdjustEventFailure& EventFailure);

    UFUNCTION()
    void OnDeferredDeeplink(const FString& Deeplink);

    UFUNCTION()
    void OnRemoteTrigger(const FAdjustRemoteTrigger& RemoteTrigger);

    UPROPERTY()
    TObjectPtr<UAdjustDelegates> AdjustDelegates;
};
