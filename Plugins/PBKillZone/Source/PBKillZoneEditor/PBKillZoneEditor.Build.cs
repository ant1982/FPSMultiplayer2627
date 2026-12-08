using UnrealBuildTool;
public class PBKillZoneEditor : ModuleRules
{
    public PBKillZoneEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrivateDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "UnrealEd", "AssetRegistry", "PBKillZone" });
    }
}
