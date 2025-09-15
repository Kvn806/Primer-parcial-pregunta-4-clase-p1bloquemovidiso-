// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class BoyAdventure_USFX : ModuleRules
{
	public BoyAdventure_USFX(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "HeadMountedDisplay" });
	}
}
