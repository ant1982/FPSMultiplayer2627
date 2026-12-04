using UnrealBuildTool;
public class PBBoatMotionEditor : ModuleRules
{
    public PBBoatMotionEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrivateDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "UnrealEd", "AssetRegistry", "PBBoatMotion" });
    }
}
