using UnrealBuildTool;
using System.Collections.Generic;

public class FindHerEditorTarget : TargetRules
{
    public FindHerEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        bOverrideBuildEnvironment = true;
        ExtraModuleNames.Add("FindHer");
    }
}
