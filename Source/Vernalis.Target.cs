using UnrealBuildTool;
using System.Collections.Generic;

public class VernalisTarget : TargetRules
{
	public VernalisTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Vernalis");
	}
}
