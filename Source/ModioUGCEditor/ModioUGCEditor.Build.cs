/*
 *  Copyright (C) 2025 mod.io Pty Ltd. <https://mod.io>
 *
 *  This file is part of the mod.io ModioUGC Plugin.
 *
 *  Distributed under the MIT License. (See accompanying file LICENSE or
 *   view online at <https://github.com/modio/modio-ue-modiougc/blob/main/LICENSE>)
 *
 */

using UnrealBuildTool;

public class ModioUGCEditor : ModuleRules
{
    public ModioUGCEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        PrivateDependencyModuleNames.Add("ModioUGC");

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
                "PluginBrowser",
                "Modio",
                "ModioEditor",
                "ModioUGC",
                "GameplayTags"
            }
        );

        PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "Projects",
                "InputCore",
                "UnrealEd",
                "LevelEditor",
                "EditorStyle",
                "CoreUObject",
                "Engine",
                "Json",
                "JsonUtilities",
                "DeveloperToolSettings",
                "PakFile",
                "EditorWidgets",
                "UATHelper", 
                "DesktopWidgets",
                "PluginUtils",
                "AssetTools",
                "GameProjectGeneration",
                "DesktopPlatform",
                "UnrealEd",
                "Slate",
                "SlateCore",
                "SlateRHIRenderer",
                "FileUtilities",
                "EditorSubsystem",
                "ToolMenus",
                "SharedSettingsWidgets",
                "ContentBrowser",
                "UMG"
            }
        );
    }
}