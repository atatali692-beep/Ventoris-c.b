// Copyright VANTORIS. All Rights Reserved.

using UnrealBuildTool;

public class VantorUI : ModuleRules
{
	public VantorUI(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"UMG",
			"Slate",
			"SlateCore",
			"VantorCore",
			"VantorPlatform"
		});
	}
}
