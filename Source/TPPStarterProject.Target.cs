// Copyright 2025. Georgian College. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class TPPStarterProjectTarget : TargetRules
{
	public TPPStarterProjectTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V6;

		ExtraModuleNames.AddRange( new string[] { "TPPStarterProject" } );
	}
}
