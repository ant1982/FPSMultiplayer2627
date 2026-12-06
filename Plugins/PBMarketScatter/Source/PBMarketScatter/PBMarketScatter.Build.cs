using UnrealBuildTool;
public class PBMarketScatter : ModuleRules {
 public PBMarketScatter(ReadOnlyTargetRules Target) : base(Target) {
  PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
  PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
  if (Target.bBuildEditor) { PrivateDependencyModuleNames.AddRange(new string[] { "AssetRegistry", "MeshDescription" }); }
 }
}
