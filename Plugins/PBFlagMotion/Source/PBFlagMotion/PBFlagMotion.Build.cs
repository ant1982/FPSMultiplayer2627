using UnrealBuildTool;
public class PBFlagMotion : ModuleRules
{
 public PBFlagMotion(ReadOnlyTargetRules Target) : base(Target)
 {
  PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
  PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
 }
}
