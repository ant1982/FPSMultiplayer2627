using UnrealBuildTool;
public class PBBoatWater : ModuleRules { public PBBoatWater(ReadOnlyTargetRules Target) : base(Target) { PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs; PrivateDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" }); PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" }); } }
