#include "Modules/ModuleManager.h"
#include "HAL/IConsoleManager.h"
#include "PBBoatMotionActors.h"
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
    bool CreateBoatBP(const TCHAR* AssetName, UClass* Parent)
    {
        const FString Name(AssetName);
        const FString PackageName = FString(TEXT("/Game/PortoBelluno/BoatMotion/")) + Name;
        const FString ObjectPath = PackageName + TEXT(".") + Name;
        if (FPackageName::DoesPackageExist(PackageName) || FindObject<UObject>(nullptr, *ObjectPath))
        {
            UE_LOG(LogTemp, Display, TEXT("PBBoatMotion: %s exists; not overwritten."), *ObjectPath);
            return true;
        }
        UPackage* Package = CreatePackage(*PackageName);
        if (!Package) return false;
        UBlueprint* BP = FKismetEditorUtilities::CreateBlueprint(Parent, Package, FName(*Name), BPTYPE_Normal,
            UBlueprint::StaticClass(), UBlueprintGeneratedClass::StaticClass(), FName(TEXT("PBBoatMotion")));
        if (!BP) return false;
        BP->SetFlags(RF_Public | RF_Standalone);
        FAssetRegistryModule::AssetCreated(BP);
        FKismetEditorUtilities::CompileBlueprint(BP);
        Package->MarkPackageDirty();
        const FString Filename = FPackageName::LongPackageNameToFilename(PackageName, FPackageName::GetAssetPackageExtension());
        IFileManager::Get().MakeDirectory(*FPaths::GetPath(Filename), true);
        FSavePackageArgs Args;
        Args.TopLevelFlags = RF_Public | RF_Standalone;
        const bool bSaved = UPackage::SavePackage(Package, BP, *Filename, Args);
        UE_LOG(LogTemp, Display, TEXT("PBBoatMotion: %s %s"), bSaved ? TEXT("saved") : TEXT("save failed"), *ObjectPath);
        return bSaved && BP->Status != BS_Error;
    }
    void InstallBoats()
    {
        const bool A = CreateBoatBP(TEXT("BP_PB_DockedBoat"), APBDockedBoat::StaticClass());
        const bool B = CreateBoatBP(TEXT("BP_PB_PatrolBoat"), APBPatrolBoat::StaticClass());
        if (A && B)
        {
            UE_LOG(LogTemp, Display, TEXT("PBBoatMotion: ready. /Game/PortoBelluno/BoatMotion. Assign BoatMesh and press Play or Simulate."));
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("PBBoatMotion: one or more Blueprints failed to save or compile. See preceding messages."));
        }
    }
    FAutoConsoleCommand InstallCommand(TEXT("PBBoatMotion.Install"), TEXT("Create two Boat Motion Blueprint assets without overwriting existing assets."), FConsoleCommandDelegate::CreateStatic(&InstallBoats));
}
IMPLEMENT_MODULE(FDefaultModuleImpl, PBBoatMotionEditor)
