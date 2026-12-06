using UnrealBuildTool;
public class PBFlagMotionEditor : ModuleRules
{
 public PBFlagMotionEditor(ReadOnlyTargetRules Target) : base(Target)
 {
  PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
  PrivateDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "UnrealEd", "AssetRegistry", "Projects", "PythonScriptPlugin", "PBFlagMotion" });
 }
}
