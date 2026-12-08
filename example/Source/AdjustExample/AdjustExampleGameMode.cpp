//
//  AdjustExampleGameMode.cpp
//  Adjust SDK
//
//  Created by Uglješa Erceg (@uerceg) on 8th December 2026.
//  Copyright © 2026-Present Adjust GmbH. All rights reserved.
//

#include "AdjustExampleGameMode.h"
#include "SAdjustExampleScreen.h"
#include "Adjust.h"
#include "AdjustConfig.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#if PLATFORM_IOS
#include "IOS/IOSApplication.h"
#endif

AAdjustExampleGameMode::AAdjustExampleGameMode()
{
    // the app is a single screen, there is nothing to walk around in
    DefaultPawnClass = nullptr;
}

void AAdjustExampleGameMode::BeginPlay()
{
    Super::BeginPlay();

#if PLATFORM_IOS
    // with the UIScene lifecycle, UE 5.8 reads the safe area only after the screen rotates,
    // and this app never rotates, so the safe area is read once here
    dispatch_async(dispatch_get_main_queue(), ^{
        FIOSApplication::UpdateSafeZoneAfterRotation();
    });
#endif

    InitAdjust();

    if (GEngine != nullptr && GEngine->GameViewport != nullptr)
    {
        TSharedRef<SAdjustExampleScreen> Screen = SNew(SAdjustExampleScreen);
        GEngine->GameViewport->bDisableWorldRendering = true;
        GEngine->GameViewport->AddViewportWidgetContent(Screen);
        Screen->RefreshSdkState();
    }
}

void AAdjustExampleGameMode::InitAdjust()
{
    // delegates need to be bound before the SDK is initialized
    AdjustDelegates = NewObject<UAdjustDelegates>(this);
    AdjustDelegates->OnAttributionChangedDelegate.AddDynamic(this, &AAdjustExampleGameMode::OnAttributionChanged);
    AdjustDelegates->OnSessionSuccessDelegate.AddDynamic(this, &AAdjustExampleGameMode::OnSessionSuccess);
    AdjustDelegates->OnSessionFailureDelegate.AddDynamic(this, &AAdjustExampleGameMode::OnSessionFailure);
    AdjustDelegates->OnEventSuccessDelegate.AddDynamic(this, &AAdjustExampleGameMode::OnEventSuccess);
    AdjustDelegates->OnEventFailureDelegate.AddDynamic(this, &AAdjustExampleGameMode::OnEventFailure);
    AdjustDelegates->OnDeferredDeeplinkDelegate.AddDynamic(this, &AAdjustExampleGameMode::OnDeferredDeeplink);
    AdjustDelegates->OnRemoteTriggerDelegate.AddDynamic(this, &AAdjustExampleGameMode::OnRemoteTrigger);

    FAdjustConfig AdjustConfig;
    AdjustConfig.AppToken = TEXT("2fm9gkqubvpc");
    AdjustConfig.Environment = EAdjustEnvironment::Sandbox;
    AdjustConfig.LogLevel = EAdjustLogLevel::Verbose;

    UAdjust::AddGlobalCallbackParameter(TEXT("dummy_foo"), TEXT("dummy_bar"));
    UAdjust::AddGlobalCallbackParameter(TEXT("dummy_foo_foo"), TEXT("dummy_bar"));
    UAdjust::AddGlobalPartnerParameter(TEXT("dummy_foo"), TEXT("dummy_bar"));
    UAdjust::AddGlobalPartnerParameter(TEXT("dummy_foo_foo"), TEXT("dummy_bar"));
    UAdjust::RemoveGlobalCallbackParameter(TEXT("dummy_foo"));
    UAdjust::RemoveGlobalPartnerParameter(TEXT("dummy_foo"));

    UAdjust::InitSdk(AdjustConfig);
}

void AAdjustExampleGameMode::OnAttributionChanged(const FAdjustAttribution& Attribution)
{
    UE_LOG(LogTemp, Log, TEXT("[AdjustExample]: Attribution changed: %s"), *Attribution.JsonResponse);
}

void AAdjustExampleGameMode::OnSessionSuccess(const FAdjustSessionSuccess& SessionSuccess)
{
    UE_LOG(LogTemp, Log, TEXT("[AdjustExample]: Session tracking succeeded: %s"), *SessionSuccess.Message);
}

void AAdjustExampleGameMode::OnSessionFailure(const FAdjustSessionFailure& SessionFailure)
{
    UE_LOG(LogTemp, Log, TEXT("[AdjustExample]: Session tracking failed: %s"), *SessionFailure.Message);
}

void AAdjustExampleGameMode::OnEventSuccess(const FAdjustEventSuccess& EventSuccess)
{
    UE_LOG(LogTemp, Log, TEXT("[AdjustExample]: Event tracking succeeded: %s"), *EventSuccess.EventToken);
}

void AAdjustExampleGameMode::OnEventFailure(const FAdjustEventFailure& EventFailure)
{
    UE_LOG(LogTemp, Log, TEXT("[AdjustExample]: Event tracking failed: %s"), *EventFailure.EventToken);
}

void AAdjustExampleGameMode::OnDeferredDeeplink(const FString& Deeplink)
{
    UE_LOG(LogTemp, Log, TEXT("[AdjustExample]: Deferred deep link: %s"), *Deeplink);
}

void AAdjustExampleGameMode::OnRemoteTrigger(const FAdjustRemoteTrigger& RemoteTrigger)
{
    UE_LOG(LogTemp, Log, TEXT("[AdjustExample]: Remote trigger: %s %s"), *RemoteTrigger.Label, *RemoteTrigger.Payload);
}
