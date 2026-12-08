#include "Modules/ModuleManager.h"
#include "HAL/IConsoleManager.h"
#include "PBKillZoneActor.h"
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
    bool CreateKillZoneBP(const TCHAR* AssetName, UClass* Parent)
    {
        const FString Name(AssetName);
        const FString PackageName = FString(TEXT("/Game/PortoBelluno/KillZone/")) + Name;
        const FString ObjectPath = PackageName + TEXT(".") + Name;
        if (FPackageName::DoesPackageExist(PackageName) || FindObject<UObject>(nullptr, *ObjectPath))
        {
            UBlueprint* Existing = LoadObject<UBlueprint>(nullptr, *ObjectPath);
            if (!Existing || !Existing->GeneratedClass || !Existing->GeneratedClass->IsChildOf(Parent) || Existing->Status == BS_Error)
            {
                UE_LOG(LogTemp, Error, TEXT("PBKillZone: incompatible or invalid existing asset at %s; not overwritten."), *ObjectPath);
                return false;
            }
            UE_LOG(LogTemp, Display, TEXT("PBKillZone: %s exists; not overwritten."), *ObjectPath);
            return true;
        }
        UPackage* Package = CreatePackage(*PackageName);
        if (!Package) return false;
        UBlueprint* BP = FKismetEditorUtilities::CreateBlueprint(Parent, Package, FName(*Name), BPTYPE_Normal,
            UBlueprint::StaticClass(), UBlueprintGeneratedClass::StaticClass(), FName(TEXT("PBKillZone")));
        if (!BP) return false;
        BP->SetFlags(RF_Public | RF_Standalone);
        FAssetRegistryModule::AssetCreated(BP);
        FKismetEditorUtilities::CompileBlueprint(BP);
        if (BP->Status == BS_Error) return false;
        Package->MarkPackageDirty();
        const FString Filename = FPackageName::LongPackageNameToFilename(PackageName, FPackageName::GetAssetPackageExtension());
        IFileManager::Get().MakeDirectory(*FPaths::GetPath(Filename), true);
        FSavePackageArgs Args;
        Args.TopLevelFlags = RF_Public | RF_Standalone;
        const bool bSaved = UPackage::SavePackage(Package, BP, *Filename, Args);
        UE_LOG(LogTemp, Display, TEXT("PBKillZone: %s %s"), bSaved ? TEXT("saved") : TEXT("save failed"), *ObjectPath);
        return bSaved && BP->Status != BS_Error;
    }
    void InstallKillZone()
    {
        if (CreateKillZoneBP(TEXT("BP_PB_KillZone"), APBKillZoneActor::StaticClass()))
        {
            UE_LOG(LogTemp, Display, TEXT("PBKillZone: ready. /Game/PortoBelluno/KillZone/BP_PB_KillZone. Drag into level and scale."));
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("PBKillZone: Blueprint creation, compilation or save failed."));
        }
    }
    FAutoConsoleCommand InstallCommand(TEXT("PBKillZone.Install"), TEXT("Create the Kill Zone Blueprint without overwriting existing assets."), FConsoleCommandDelegate::CreateStatic(&InstallKillZone));
}
IMPLEMENT_MODULE(FDefaultModuleImpl, PBKillZoneEditor)
