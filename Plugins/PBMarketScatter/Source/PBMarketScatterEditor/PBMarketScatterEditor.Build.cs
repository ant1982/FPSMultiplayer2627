using UnrealBuildTool;
public class PBMarketScatterEditor : ModuleRules {
 public PBMarketScatterEditor(ReadOnlyTargetRules Target) : base(Target) {
  PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
  PrivateDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "UnrealEd", "AssetRegistry", "PBMarketScatter" });
 }
}
