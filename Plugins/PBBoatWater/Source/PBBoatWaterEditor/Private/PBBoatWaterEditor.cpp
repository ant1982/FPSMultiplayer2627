#include "Modules/ModuleManager.h"
#include "HAL/IConsoleManager.h"
#include "ContentBrowserModule.h"
#include "IContentBrowserSingleton.h"
#include "AssetToolsModule.h"
#include "IAssetTools.h"
#include "AssetRegistry/AssetData.h"
#include "Factories/MaterialParameterCollectionFactoryNew.h"
#include "MaterialEditingLibrary.h"
#include "Materials/Material.h"
#include "Materials/MaterialInstance.h"
#include "Materials/MaterialExpressionCustom.h"
#include "Materials/MaterialExpressionWorldPosition.h"
#include "Materials/MaterialExpressionTruncateLWC.h"
#include "Materials/MaterialExpressionCollectionParameter.h"
#include "Materials/MaterialExpressionStaticSwitchParameter.h"
#include "Materials/MaterialExpressionGetMaterialAttributes.h"
#include "Materials/MaterialExpressionSetMaterialAttributes.h"
#include "Materials/MaterialExpressionMultiply.h"
#include "Materials/MaterialParameterCollection.h"
#include "ScopedTransaction.h"
#include "UObject/UnrealType.h"
#include "MaterialExpressionIO.h"
#include "PBBoatWaterSubsystem.h"
#include "PBBoatMaskCode.h"

namespace {
// Create the entire disconnected branch without triggering a shader compile per node.
// The material editor must be closed while installing.
template<class T> T* Make(UMaterial* M,int32 X,int32 Y) {
    T* E=NewObject<T>(M,NAME_None,RF_Transactional);
    if(!E) return nullptr;
    E->Material=M; E->MaterialExpressionGuid=FGuid::NewGuid();
    E->MaterialExpressionEditorX=X; E->MaterialExpressionEditorY=Y;
    M->GetExpressionCollection().AddExpression(E);
    return E;
}
void Fail(const TCHAR* Message) { UE_LOG(LogTemp,Error,TEXT("PB V4: %s"),Message); }
UMaterialParameterCollection* GetOrMakeCollection() {
    auto* C=LoadObject<UMaterialParameterCollection>(nullptr,PBBoatWater::CollectionPath,nullptr,LOAD_NoWarn|LOAD_Quiet);
    if(C) {
        for(int32 i=0;i<PBBoatWater::Slots;++i) {
            for(const TCHAR* S:{TEXT("O"),TEXT("X"),TEXT("Y"),TEXT("Z"),TEXT("T")}) {
                if(!C->GetParameterId(PBBoatWater::Param(i,S)).IsValid()) { Fail(TEXT("Existing V4 collection has unexpected schema. Do not overwrite it.")); return nullptr; }
            }
        }
        return C;
    }
    auto& Tools=FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();
    auto* Factory=NewObject<UMaterialParameterCollectionFactoryNew>();
    C=Cast<UMaterialParameterCollection>(Tools.CreateAsset(TEXT("MPC_PBBoatWaterV4"),TEXT("/Game/RAUL/Materials/PortoBelluno_BoatWaterV4"),UMaterialParameterCollection::StaticClass(),Factory));
    if(!C) { Fail(TEXT("Could not create parameter collection.")); return nullptr; }
    C->Modify(); C->PreEditChange(nullptr);
    for(int32 i=0;i<PBBoatWater::Slots;++i) {
        for(const TCHAR* S:{TEXT("O"),TEXT("X"),TEXT("Y"),TEXT("Z")}) {
            FCollectionVectorParameter P; P.ParameterName=PBBoatWater::Param(i,S); P.Id=FGuid::NewGuid(); P.DefaultValue=FLinearColor(0,0,0,0); C->VectorParameters.Add(P);
        }
        FCollectionScalarParameter P; P.ParameterName=PBBoatWater::Param(i,TEXT("T")); P.Id=FGuid::NewGuid(); P.DefaultValue=0.f; C->ScalarParameters.Add(P);
    }
    FPropertyChangedEvent Changed(FindFProperty<FProperty>(UMaterialParameterCollection::StaticClass(),GET_MEMBER_NAME_CHECKED(UMaterialParameterCollection,VectorParameters)),EPropertyChangeType::ArrayAdd);
    C->PostEditChangeProperty(Changed); C->MarkPackageDirty();
    return C;
}
void Install() {
    TArray<FAssetData> Selected;
    FModuleManager::LoadModuleChecked<FContentBrowserModule>("ContentBrowser").Get().GetSelectedAssets(Selected);
    if(Selected.Num()!=1) { Fail(TEXT("Select exactly one working V2 material or material instance in Content Browser.")); return; }
    auto* Interface=Cast<UMaterialInterface>(Selected[0].GetAsset());
    auto* M=Interface?Interface->GetMaterial():nullptr;
    if(!M || !M->GetPathName().StartsWith(TEXT("/Game/")) || M->GetName()!=TEXT("M_PortoBelluno_Water_V2")) { Fail(TEXT("Expected M_PortoBelluno_Water_V2 or its working instance. Original Water plugin assets are never modified.")); return; }
    if(M->GetBlendMode()!=BLEND_Masked) { Fail(TEXT("Expected Masked water material.")); return; }
    FExpressionInput* Root=M->GetExpressionInputForProperty(MP_MaterialAttributes);
    if(!Root) { Fail(TEXT("Material Attributes root not found.")); return; }
    UMaterialExpressionStaticSwitchParameter* Switch=nullptr;
    UMaterialExpressionCustom* V2=nullptr;
    UMaterialExpressionCustom* V4=nullptr;
    TArray<UMaterialExpressionSetMaterialAttributes*> Sets;
    for(UMaterialExpression* E:M->GetExpressions()) {
        if(auto* S=Cast<UMaterialExpressionStaticSwitchParameter>(E)) if(S->ParameterName==FName(TEXT("Enable Water VS Mapping"))) Switch=S;
        if(auto* C=Cast<UMaterialExpressionCustom>(E)) {
            if(C->Desc.Contains(TEXT("PB V2: Boat mask")) || C->Code.Contains(TEXT("PB_V3_MULTI_BOAT_MASK"))) V2=C;
            if(C->Code.Contains(TEXT("PB_V4_DYNAMIC_HULLS"))) V4=C;
        }
        if(auto* S=Cast<UMaterialExpressionSetMaterialAttributes>(E)) Sets.Add(S);
    }
    if(!Switch || !V2) { Fail(TEXT("Required V2 graph nodes were not found; no material edits made.")); return; }
    UMaterialExpressionSetMaterialAttributes* Set=nullptr;
    UMaterialExpressionMultiply* Mul=nullptr;
    for(auto* S:Sets) {
        auto* In0=S->GetInput(0); auto* In1=S->GetInput(1);
        if(!In0 || !In1 || In0->Expression!=Switch) continue;
        auto* Candidate=Cast<UMaterialExpressionMultiply>(In1->Expression);
        if(!Candidate) continue;
        auto* Get=Cast<UMaterialExpressionGetMaterialAttributes>(Candidate->A.Expression);
        if(!Get || !Get->GetInput(0) || Get->GetInput(0)->Expression!=Switch || Candidate->A.OutputIndex!=1) continue;
        if(Set) { Fail(TEXT("More than one matching V2 mask branch; no material edits made.")); return; }
        Set=S; Mul=Candidate;
    }
    if(!Set || !Mul || (Root->Expression!=Switch && Root->Expression!=Set)) { Fail(TEXT("Expected the V2 Get/Multiply/Set branch from the supplied graph. No edits made.")); return; }
    if(Mul->B.Expression && Mul->B.Expression!=V2 && Mul->B.Expression!=V4) { Fail(TEXT("Multiply B contains an unexpected connection. Remove test OneMinus and disconnect B before installing.")); return; }
    if(V4) {
        const FScopedTransaction Tx(NSLOCTEXT("PBBoatWater","Reconnect","Reconnect PB V4"));
        M->Modify(); Mul->Modify(); Mul->B.Connect(0,V4); Root->Connect(0,Set);
        UMaterialEditingLibrary::RecompileMaterial(M); M->MarkPackageDirty();
        UE_LOG(LogTemp,Display,TEXT("PB V4 already exists; reconnected existing dynamic mask. Save All after verifying.")); return;
    }
    auto* Collection=GetOrMakeCollection(); if(!Collection) return;
    const FScopedTransaction Tx(NSLOCTEXT("PBBoatWater","Install","Install PB V4 dynamic water mask"));
    M->Modify(); Mul->Modify(); V2->Modify();
    auto* World=Make<UMaterialExpressionWorldPosition>(M,4400,-1250);
    auto* Truncate=Make<UMaterialExpressionTruncateLWC>(M,4850,-1250);
    auto* Custom=Make<UMaterialExpressionCustom>(M,6100,-1250);
    if(!World || !Truncate || !Truncate->GetInput(0) || !Custom) { Fail(TEXT("Could not create V4 expressions. Undo installation; original root is unchanged.")); return; }
    Custom->Desc=TEXT("PB V4 Dynamic Hulls (1=water, 0=inside boat)");
    Custom->OutputType=CMOT_Float1; Custom->Inputs.Reset();
    FCustomInput WInput; WInput.InputName=FName(TEXT("World")); Truncate->GetInput(0)->Connect(0,World); WInput.Input.Connect(0,Truncate); Custom->Inputs.Add(WInput);
    int32 Row=0;
    for(int32 i=0;i<PBBoatWater::Slots;++i) {
        for(const TCHAR* S:{TEXT("O"),TEXT("X"),TEXT("Y"),TEXT("Z"),TEXT("T")}) {
            auto* P=Make<UMaterialExpressionCollectionParameter>(M,4400+int32(Row%5)*300,-1500-int32(Row/5)*120);
            if(!P) { Fail(TEXT("Could not create collection input. Undo installation; original root is unchanged.")); return; }
            P->Collection=Collection; P->ParameterName=PBBoatWater::Param(i,S); P->ParameterId=Collection->GetParameterId(P->ParameterName);
            FCustomInput Input; Input.InputName=P->ParameterName; Input.Input.Connect(0,P); Custom->Inputs.Add(Input); ++Row;
        }
    }
    Custom->Code=PBBuildMaskCode();
    // Preserve the existing opacity mask on Multiply A. Replace only its B.
    // No stale constant mask remains even if the old Custom is accidentally reconnected.
    V2->Code=TEXT("return 1.0; // PB V2 disabled by V4");
    Mul->B.Connect(0,Custom); Root->Connect(0,Set);
    UMaterialEditingLibrary::RecompileMaterial(M); M->MarkPackageDirty();
    UE_LOG(LogTemp,Display,TEXT("PB V4 installed. Wait for shader compile, inspect water, then Save All (including MPC). Instance switches unchanged. Realtime viewport required for editor updates."));
}
void Disable() {
    TArray<FAssetData> Selected;
    FModuleManager::LoadModuleChecked<FContentBrowserModule>("ContentBrowser").Get().GetSelectedAssets(Selected);
    if(Selected.Num()!=1) { Fail(TEXT("Select the working V2 material or its instance.")); return; }
    auto* Interface=Cast<UMaterialInterface>(Selected[0].GetAsset()); auto* M=Interface?Interface->GetMaterial():nullptr;
    if(!M || M->GetName()!=TEXT("M_PortoBelluno_Water_V2") || !M->GetPathName().StartsWith(TEXT("/Game/"))) return;
    for(UMaterialExpression* E:M->GetExpressions()) if(auto* Mul=Cast<UMaterialExpressionMultiply>(E)) {
        auto* C=Cast<UMaterialExpressionCustom>(Mul->B.Expression);
        if(C && C->Code.Contains(TEXT("PB_V4_DYNAMIC_HULLS"))) {
            const FScopedTransaction Tx(NSLOCTEXT("PBBoatWater","Disable","Disable PB V4"));
            M->Modify(); Mul->Modify(); Mul->B=FExpressionInput(); Mul->ConstB=1.f;
            UMaterialEditingLibrary::RecompileMaterial(M); M->MarkPackageDirty();
            UE_LOG(LogTemp,Display,TEXT("PB V4 disabled; original opacity mask remains. Save All.")); return;
        }
    }
    Fail(TEXT("No connected V4 mask found."));
}
}
class FPBBoatWaterEditorModule : public IModuleInterface {
    IConsoleObject* InstallCommand=nullptr;
    IConsoleObject* DisableCommand=nullptr;
public:
    void StartupModule() override {
        InstallCommand=IConsoleManager::Get().RegisterConsoleCommand(TEXT("PBBoat.Install"),TEXT("Install the V4 mask into the selected working V2 material"),FConsoleCommandDelegate::CreateStatic(&Install),ECVF_Default);
        DisableCommand=IConsoleManager::Get().RegisterConsoleCommand(TEXT("PBBoat.Disable"),TEXT("Disable the V4 mask on the selected material"),FConsoleCommandDelegate::CreateStatic(&Disable),ECVF_Default);
    }
    void ShutdownModule() override {
        if(InstallCommand) IConsoleManager::Get().UnregisterConsoleObject(InstallCommand);
        if(DisableCommand) IConsoleManager::Get().UnregisterConsoleObject(DisableCommand);
    }
};
IMPLEMENT_MODULE(FPBBoatWaterEditorModule,PBBoatWaterEditor)
