// Copyright VANTORIS. All Rights Reserved.

using UnrealBuildTool;

public class VantorInputCamera : ModuleRules
{
	public VantorInputCamera(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"EnhancedInput",
			"InputCore",
			"VantorCore",
			"VantorWorld"
		});
	}
}
