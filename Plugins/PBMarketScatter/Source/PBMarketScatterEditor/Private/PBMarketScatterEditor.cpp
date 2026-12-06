#include "Modules/ModuleManager.h"
#include "HAL/IConsoleManager.h"
#include "PBMarketScatterBox.h"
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
    bool CreateScatterBP(const TCHAR* AssetName, UClass* Parent)
    {
        const FString Name(AssetName);
        const FString PackageName = FString(TEXT("/Game/PortoBelluno/MarketScatter/")) + Name;
        const FString ObjectPath = PackageName + TEXT(".") + Name;
        if (FPackageName::DoesPackageExist(PackageName) || FindObject<UObject>(nullptr, *ObjectPath))
        {
            UE_LOG(LogTemp, Display, TEXT("PBMarketScatter: %s exists; not overwritten."), *ObjectPath);
            return true;
        }
        UPackage* Package = CreatePackage(*PackageName);
        if (!Package) return false;
        UBlueprint* BP = FKismetEditorUtilities::CreateBlueprint(Parent, Package, FName(*Name), BPTYPE_Normal,
            UBlueprint::StaticClass(), UBlueprintGeneratedClass::StaticClass(), FName(TEXT("PBMarketScatter")));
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
        UE_LOG(LogTemp, Display, TEXT("PBMarketScatter: %s %s"), bSaved ? TEXT("saved") : TEXT("save failed"), *ObjectPath);
        return bSaved && BP->Status != BS_Error;
    }
    void InstallScatter()
    {
        const bool OK = CreateScatterBP(TEXT("BP_PB_MarketScatterBox"), APBMarketScatterBox::StaticClass());
        if (OK) { UE_LOG(LogTemp, Display, TEXT("PBMarketScatter: ready. /Game/PortoBelluno/MarketScatter. Drag BP into level and scale volume.")); }
        else { UE_LOG(LogTemp, Error, TEXT("PBMarketScatter: Blueprint creation failed.")); }
    }
    FAutoConsoleCommand InstallCommand(TEXT("PBMarketScatter.Install"), TEXT("Create Market Scatter Blueprint without overwriting existing assets."), FConsoleCommandDelegate::CreateStatic(&InstallScatter));
}
IMPLEMENT_MODULE(FDefaultModuleImpl, PBMarketScatterEditor)
