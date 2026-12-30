// Copyright VANTORIS. All Rights Reserved.

using UnrealBuildTool;

public class VantorWorld : ModuleRules
{
	public VantorWorld(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"VantorCore",
			"VantorPlatform"
		});
	}
}
