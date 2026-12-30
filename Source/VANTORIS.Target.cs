// Copyright VANTORIS. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class VANTORISTarget : TargetRules
{
	public VANTORISTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
		ExtraModuleNames.AddRange(new string[] { "VantorCore", "VantorPlatform", "VantorUI", "VantorWorld", "VantorInputCamera" });
	}
}
