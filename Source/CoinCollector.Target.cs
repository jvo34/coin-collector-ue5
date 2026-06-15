using UnrealBuildTool;
using System.Collections.Generic;

public class CoinCollectorTarget : TargetRules
{
    public CoinCollectorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("CoinCollector");
    }
}
