#include "Modules/ModuleManager.h"
#include "HAL/IConsoleManager.h"
#include "Interfaces/IPluginManager.h"
#include "IPythonScriptPlugin.h"
#include "PBWindFlag.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Blueprint.h"
#include "Engine/BlueprintGeneratedClass.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Misc/PackageName.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"
#include "UObject/Package.h"
#include "UObject/SavePackage.h"

namespace
{
    const TCHAR* Dest = TEXT("/Game/PortoBelluno/FlagMotion/");
    bool CreateFlagBP(const FString& Suffix)
    {
        const FString MeshName = TEXT("SM_Flag_") + Suffix;
        const FString MeshPath = FString(Dest) + TEXT("Meshes/") + MeshName + TEXT(".") + MeshName;
        UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, *MeshPath);
        if (!Mesh) { UE_LOG(LogTemp, Error, TEXT("PBFlagMotion: mesh missing: %s"), *MeshPath); return false; }
        const FString Name = TEXT("BP_PB_Flag_") + Suffix;
        const FString PackageName = FString(Dest) + Name;
        const FString ObjectPath = PackageName + TEXT(".") + Name;
        UBlueprint* BP = nullptr;
        if (FPackageName::DoesPackageExist(PackageName))
        {
            BP = LoadObject<UBlueprint>(nullptr, *ObjectPath);
            if (BP && BP->GeneratedClass)
            {
                APBWindFlag* Existing = Cast<APBWindFlag>(BP->GeneratedClass->GetDefaultObject());
                if (Existing && Existing->FlagAsset) { UE_LOG(LogTemp, Display, TEXT("PBFlagMotion: %s already exists, kept."), *Name); return true; }
            }
            if (!BP) { return false; }
        }
        else
        {
            UPackage* Package = CreatePackage(*PackageName);
            if (!Package) { return false; }
            BP = FKismetEditorUtilities::CreateBlueprint(APBWindFlag::StaticClass(), Package, FName(*Name), BPTYPE_Normal,
                UBlueprint::StaticClass(), UBlueprintGeneratedClass::StaticClass(), FName(TEXT("PBFlagMotion")));
            if (!BP) { return false; }
            BP->SetFlags(RF_Public | RF_Standalone);
            FAssetRegistryModule::AssetCreated(BP);
        }
        FKismetEditorUtilities::CompileBlueprint(BP);
        if (!BP->GeneratedClass || BP->Status == BS_Error) { return false; }
        APBWindFlag* CDO = Cast<APBWindFlag>(BP->GeneratedClass->GetDefaultObject());
        if (!CDO || !CDO->FlagMesh) { return false; }
        CDO->Modify();
        CDO->FlagAsset = Mesh;
        CDO->FlagMesh->Modify();
        CDO->FlagMesh->SetStaticMesh(Mesh);
        UPackage* Package = BP->GetOutermost();
        Package->MarkPackageDirty();
        const FString Filename = FPackageName::LongPackageNameToFilename(PackageName, FPackageName::GetAssetPackageExtension());
        IFileManager::Get().MakeDirectory(*FPaths::GetPath(Filename), true);
        FSavePackageArgs Args;
        Args.TopLevelFlags = RF_Public | RF_Standalone;
        const bool bSaved = UPackage::SavePackage(Package, BP, *Filename, Args);
        UE_LOG(LogTemp, Display, TEXT("PBFlagMotion: %s %s"), bSaved ? TEXT("saved") : TEXT("save failed"), *ObjectPath);
        return bSaved;
    }
    void Install()
    {
        IPythonScriptPlugin* Python = IPythonScriptPlugin::Get();
        if (!Python || !Python->IsPythonAvailable()) { UE_LOG(LogTemp, Error, TEXT("PBFlagMotion: enable Python Editor Script Plugin and restart the editor.")); return; }
        const TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT("PBFlagMotion"));
        if (!Plugin.IsValid()) { return; }
        FString Path = FPaths::ConvertRelativePathToFull(FPaths::Combine(Plugin->GetBaseDir(), TEXT("Resources/InstallFlagAssets.py")));
        if (!IFileManager::Get().FileExists(*Path)) { UE_LOG(LogTemp, Error, TEXT("PBFlagMotion: installer missing: %s"), *Path); return; }
        Path.ReplaceInline(TEXT("\\"), TEXT("/"));
        Path.ReplaceInline(TEXT("'"), TEXT("\\'"));
        const FString Command = FString::Printf(TEXT("import runpy; runpy.run_path('%s', run_name='__main__')"), *Path);
        // Legacy FBX importer respects REPLACE vertex colors. Restore the user's setting immediately.
        IConsoleVariable* FBX = IConsoleManager::Get().FindConsoleVariable(TEXT("Interchange.FeatureFlags.Import.FBX"));
        const int32 OldFBX = FBX ? FBX->GetInt() : 0;
        const EConsoleVariableFlags Priority = FBX ? static_cast<EConsoleVariableFlags>(FBX->GetFlags() & ECVF_SetByMask) : ECVF_SetByCode;
        if (FBX) { FBX->Set(0, Priority); }
        const bool bImported = Python->ExecPythonCommand(*Command);
        if (FBX) { FBX->Set(OldFBX, Priority); }
        if (!bImported) { UE_LOG(LogTemp, Error, TEXT("PBFlagMotion: asset setup failed; see Python error above.")); return; }
        const bool A = CreateFlagBP(TEXT("Blue_Crow"));
        const bool B = CreateFlagBP(TEXT("Red_Snake"));
        if (A && B) { UE_LOG(LogTemp, Display, TEXT("PBFlagMotion: ready. /Game/PortoBelluno/FlagMotion. Drag flag BP into level, enable Realtime viewport.")); }
        else { UE_LOG(LogTemp, Error, TEXT("PBFlagMotion: Blueprint creation incomplete.")); }
    }
    FAutoConsoleCommand InstallCommand(TEXT("PBFlagMotion.Install"), TEXT("Import supplied flag assets and create two wind flag Blueprints."), FConsoleCommandDelegate::CreateStatic(&Install));
}
IMPLEMENT_MODULE(FDefaultModuleImpl, PBFlagMotionEditor)
