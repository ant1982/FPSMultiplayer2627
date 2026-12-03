using UnrealBuildTool;
public class PBBoatWaterEditor : ModuleRules { public PBBoatWaterEditor(ReadOnlyTargetRules Target) : base(Target) { PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs; PrivateDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "UnrealEd", "AssetTools", "ContentBrowser", "AssetRegistry", "MaterialEditor", "PBBoatWater" });  } }
