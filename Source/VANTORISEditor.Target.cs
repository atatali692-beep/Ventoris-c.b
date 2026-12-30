// Copyright VANTORIS. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class VANTORISEditorTarget : TargetRules
{
	public VANTORISEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
		ExtraModuleNames.AddRange(new string[] { "VantorCore", "VantorPlatform", "VantorUI", "VantorWorld", "VantorInputCamera" });
	}
}
