// Copyright 2025. Georgian College. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class TPPStarterProjectEditorTarget : TargetRules
{
	public TPPStarterProjectEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V6;

		ExtraModuleNames.AddRange( new string[] { "TPPStarterProject" } );
	}
}
