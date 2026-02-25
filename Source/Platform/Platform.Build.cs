// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Platform : ModuleRules
{
	public Platform(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Platform",
			"Platform/Variant_Platforming",
			"Platform/Variant_Platforming/Animation",
			"Platform/Variant_Combat",
			"Platform/Variant_Combat/AI",
			"Platform/Variant_Combat/Animation",
			"Platform/Variant_Combat/Gameplay",
			"Platform/Variant_Combat/Interfaces",
			"Platform/Variant_Combat/UI",
			"Platform/Variant_SideScrolling",
			"Platform/Variant_SideScrolling/AI",
			"Platform/Variant_SideScrolling/Gameplay",
			"Platform/Variant_SideScrolling/Interfaces",
			"Platform/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
