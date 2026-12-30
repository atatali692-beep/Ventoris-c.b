// Copyright VANTORIS. All Rights Reserved.

using UnrealBuildTool;

public class VantorPlatform : ModuleRules
{
	public VantorPlatform(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"VantorCore"
		});
	}
}
