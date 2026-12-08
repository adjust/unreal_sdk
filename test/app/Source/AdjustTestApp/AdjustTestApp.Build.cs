//
//  AdjustTestApp.Build.cs
//  Adjust SDK
//
//  Created by Uglješa Erceg (@uerceg) on 8th December 2026.
//  Copyright © 2026-Present Adjust GmbH. All rights reserved.
//

using UnrealBuildTool;

public class AdjustTestApp : ModuleRules
{
    public AdjustTestApp(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "Slate", "SlateCore", "ApplicationCore", "Adjust", "AdjustTest" });
    }
}
