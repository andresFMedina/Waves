// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Waves : ModuleRules
{
	public Waves(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"GameplayAbilities",
			"GameplayTasks",
			"GameplayTags",
			"UMG",
			"DeveloperSettings",
			"CommonUI",
			"CommonInput",
			"EngineCameras"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { "AIModule", "Slate", "SlateCore", "Niagara" });
	}
}