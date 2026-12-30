// Copyright VANTORIS. All Rights Reserved.

using UnrealBuildTool;

public class VantorCore : ModuleRules
{
	public VantorCore(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine"
		});
	}
}
