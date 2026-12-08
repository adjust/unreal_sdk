//
//  AdjustTestAppGameMode.cpp
//  Adjust SDK
//
//  Created by Uglješa Erceg (@uerceg) on 8th December 2026.
//  Copyright © 2026-Present Adjust GmbH. All rights reserved.
//

#include "AdjustTestAppGameMode.h"
#include "SAdjustTestScreen.h"
#include "Adjust.h"
#include "AdjustTest.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "HAL/PlatformApplicationMisc.h"
#if PLATFORM_IOS
#include "IOS/IOSApplication.h"
#endif

static const FString ServerIp = TEXT("192.168.86.241");

AAdjustTestAppGameMode::AAdjustTestAppGameMode()
{
    // the app is a single screen, there is nothing to walk around in
    DefaultPawnClass = nullptr;
}

void AAdjustTestAppGameMode::BeginPlay()
{
    Super::BeginPlay();

#if PLATFORM_IOS
    // with the UIScene lifecycle, UE 5.8 reads the safe area only after the screen rotates,
    // and this app never rotates, so the safe area is read once here
    dispatch_async(dispatch_get_main_queue(), ^{
        FIOSApplication::UpdateSafeZoneAfterRotation();
    });
#endif

    // the phone must not lock while a test session runs
    FPlatformApplicationMisc::ControlScreensaver(FGenericPlatformApplicationMisc::EScreenSaverAction::Disable);

    // the test library adds the protocol and, on Android, switches to the https port
    const FString BaseUrl = ServerIp + TEXT(":8080");
    const FString ControlUrl = TEXT("ws://") + ServerIp + TEXT(":1987");
#if PLATFORM_ANDROID
    const FString Platform = TEXT("Android");
    const FString TestUrl = TEXT("https://") + ServerIp + TEXT(":8443");
#else
    const FString Platform = TEXT("iOS");
    const FString TestUrl = TEXT("http://") + BaseUrl;
#endif

    if (GEngine != nullptr && GEngine->GameViewport != nullptr)
    {
        GEngine->GameViewport->bDisableWorldRendering = true;
        GEngine->GameViewport->AddViewportWidgetContent(
            SNew(SAdjustTestScreen)
            .Platform(Platform)
            .TestUrl(TestUrl)
            .ControlUrl(ControlUrl));
    }

    UAdjust::GetSdkVersion([BaseUrl, ControlUrl](const FString& SdkVersion) {
        UAdjustTest::StartTestSession(BaseUrl, ControlUrl, SdkVersion);
    });
}
