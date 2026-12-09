using UnrealBuildTool;
using System.Collections.Generic;

public class InfinityWorldsTarget : TargetRules
{
    public InfinityWorldsTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V2;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_0;
        ExtraModuleNames.Add("InfinityWorlds");
    }
}