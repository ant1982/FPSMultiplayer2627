#include "PBBoatWaterSubsystem.h"
#include "Modules/ModuleManager.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Engine/StaticMesh.h"
#include "EngineUtils.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Materials/MaterialParameterCollection.h"
#include "Materials/MaterialParameterCollectionInstance.h"
#include "HAL/PlatformTime.h"
IMPLEMENT_MODULE(FDefaultModuleImpl, PBBoatWater)
namespace {
struct FProfile { const TCHAR* Base; FVector Lo, Hi; };
const FProfile Profiles[] = {
{TEXT("SM_Boat_01_Sailboat"), FVector(-292.26852417,-109.65813446,-0.32867214), FVector(291.11901855,109.59394836,434.04626465)},
{TEXT("SM_Boat_02_Rowboat"), FVector(-202.71099854,-83.29118347,-0.15042065), FVector(202.83563232,83.32312775,123.60490417)},
{TEXT("SM_Boat_03_Rowboat_Oar"), FVector(-207.71101379,-85.49284363,-0.00000039), FVector(207.83566284,85.60552216,125.60476685)},
{TEXT("SM_Boat_04_Skiff_Small"), FVector(-157.71841431,-67.22142792,-0.07426077), FVector(157.80233765,66.96788788,102.60478973)}
};
int32 BoatType(const UStaticMeshComponent* C) {
    if (!IsValid(C) || !C->GetStaticMesh() || C->IsA<UInstancedStaticMeshComponent>()) return 0;
    const FString Name = C->GetStaticMesh()->GetName();
    for(int32 i=0; i<UE_ARRAY_COUNT(Profiles); ++i) {
        const FString Base(Profiles[i].Base);
        if(Name.Equals(Base+TEXT("_Blue"), ESearchCase::IgnoreCase) || Name.Equals(Base+TEXT("_Red"), ESearchCase::IgnoreCase)) return i+1;
    }
    return 0;
}
FLinearColor Pack(const FVector& V) { return FLinearColor(float(V.X),float(V.Y),float(V.Z),0.f); }
// Reconcile the FBX reference coordinates with the imported mesh's actual local bounds.
// The profiles are symmetric about local X/Y; common FBX handedness flips are harmless.
bool BuildTransform(const UStaticMeshComponent* C, int32 Type, FLinearColor& O, FLinearColor& X, FLinearColor& Y, FLinearColor& Z) {
    if (!IsValid(C) || Type<1 || Type>UE_ARRAY_COUNT(Profiles) || !C->GetStaticMesh()) return false;
    const FProfile& P = Profiles[Type-1];
    const FBox B = C->GetStaticMesh()->GetBoundingBox();
    const FVector S = B.GetSize(), R = P.Hi-P.Lo, RC = (P.Lo+P.Hi)*0.5;
    const FVector Center=B.GetCenter();
    const FTransform T=C->GetComponentTransform();
    const FVector Scale=T.GetScale3D();
    if (!B.IsValid || S.GetMin()<0.01 || FMath::Abs(Scale.X)<0.0001 || FMath::Abs(Scale.Y)<0.0001 || FMath::Abs(Scale.Z)<0.0001) return false;
    // All supplied boats are long along FBX X. Handle a common imported 90-degree yaw as well.
    const bool Swap = S.Y>S.X;
    const FVector K(R.X/(Swap?S.Y:S.X),R.Y/(Swap?S.X:S.Y),R.Z/S.Z);
    FVector LocalZero=Center;
    LocalZero[Swap?1:0]-=RC.X/K.X;
    LocalZero[Swap?0:1]-=RC.Y/K.Y;
    LocalZero.Z-=RC.Z/K.Z;
    const FVector W=T.TransformPosition(LocalZero);
    const FVector IX=T.InverseTransformVector(FVector(1,0,0));
    const FVector IY=T.InverseTransformVector(FVector(0,1,0));
    const FVector IZ=T.InverseTransformVector(FVector(0,0,1));
    const int32 A=Swap?1:0, D=Swap?0:1;
    O=Pack(W);
    X=Pack(FVector(IX[A],IY[A],IZ[A])*K.X);
    Y=Pack(FVector(IX[D],IY[D],IZ[D])*K.Y);
    Z=Pack(FVector(IX.Z,IY.Z,IZ.Z)*K.Z);
    return !W.ContainsNaN() && !IX.ContainsNaN() && !IY.ContainsNaN() && !IZ.ContainsNaN();
}
}
bool UPBBoatWaterSubsystem::DoesSupportWorldType(EWorldType::Type T) const {
    return T==EWorldType::Editor || T==EWorldType::PIE || T==EWorldType::Game || T==EWorldType::GamePreview;
}
void UPBBoatWaterSubsystem::Scan() {
    Boats.Reset();
    UWorld* W=GetWorld(); if (!W) return;
    for(TActorIterator<AActor> It(W);It;++It) {
        AActor* A=*It; if(!IsValid(A) || A->IsActorBeingDestroyed()) continue;
        TInlineComponentArray<UStaticMeshComponent*> Components(A);
        for(UStaticMeshComponent* C:Components) {
            if(!IsValid(C) || !C->IsRegistered() || !C->IsVisible() || A->IsHidden()) continue;
#if WITH_EDITOR
            if(W->WorldType==EWorldType::Editor && A->IsHiddenEd()) continue;
#endif
            const int32 Type=BoatType(C); if(Type) Boats.Add({C,Type});
        }
    }
    // Stable ordering to avoid shuffling parameters every scan.
    Boats.Sort([](const FBoat& A,const FBoat& B){return A.Component->GetPathName()<B.Component->GetPathName();});
    if(Boats.Num()>PBBoatWater::Slots && !bWarned) {
        UE_LOG(LogTemp,Warning,TEXT("PB V4: %d boats, only %d active mask slots. Extra boats remain unmasked."),Boats.Num(),PBBoatWater::Slots);
        bWarned=true;
    } else if(Boats.Num()<=PBBoatWater::Slots) bWarned=false;
}
void UPBBoatWaterSubsystem::Tick(float DeltaTime) {
    Super::Tick(DeltaTime);
    UWorld* W=GetWorld(); if(!W || W->GetNetMode()==NM_DedicatedServer || W->bIsTearingDown) return;
    const double Now=FPlatformTime::Seconds();
    if(!Collection) {
        if(Now<NextLoad) return;
        NextLoad=Now+1.;
        Collection=FindObject<UMaterialParameterCollection>(nullptr,PBBoatWater::CollectionPath);
        if(!Collection) Collection=LoadObject<UMaterialParameterCollection>(nullptr,PBBoatWater::CollectionPath,nullptr,LOAD_NoWarn|LOAD_Quiet);
        if(!Collection) return;
    }
    UMaterialParameterCollectionInstance* I=W->GetParameterCollectionInstance(Collection);
    if(!I) return;
    if(LastInstance.Get()!=I) { for(FSlot& S:Last) S.Type=-1; LastInstance=I; ScanTimer=0.f; }
    ScanTimer-=FMath::Max(DeltaTime,0.001f);
    if(ScanTimer<=0.f) { Scan(); ScanTimer=0.25f; }
    const bool Refresh=Now>=NextRefresh; if(Refresh) NextRefresh=Now+2.;
    for(int32 i=0;i<PBBoatWater::Slots;++i) {
        FSlot New; New.Type=0;
        if(Boats.IsValidIndex(i)) {
            UStaticMeshComponent* C=Boats[i].Component.Get();
            const int32 Type=BoatType(C);
            if(Type && C->IsRegistered() && C->IsVisible() && C->GetOwner() && !C->GetOwner()->IsHidden() && BuildTransform(C,Type,New.O,New.X,New.Y,New.Z)) New.Type=Type;
        }
        FSlot& Old=Last[i];
        if(New.Type) {
            if(Refresh || Old.Type<=0 || New.O!=Old.O) I->SetVectorParameterValue(PBBoatWater::Param(i,TEXT("O")),New.O);
            if(Refresh || Old.Type<=0 || New.X!=Old.X) I->SetVectorParameterValue(PBBoatWater::Param(i,TEXT("X")),New.X);
            if(Refresh || Old.Type<=0 || New.Y!=Old.Y) I->SetVectorParameterValue(PBBoatWater::Param(i,TEXT("Y")),New.Y);
            if(Refresh || Old.Type<=0 || New.Z!=Old.Z) I->SetVectorParameterValue(PBBoatWater::Param(i,TEXT("Z")),New.Z);
        }
        if(Refresh || New.Type!=Old.Type) I->SetScalarParameterValue(PBBoatWater::Param(i,TEXT("T")),float(New.Type));
        Old=New;
    }
}
void UPBBoatWaterSubsystem::Deinitialize() {
    if(auto* I=LastInstance.Get()) for(int32 i=0;i<PBBoatWater::Slots;++i) I->SetScalarParameterValue(PBBoatWater::Param(i,TEXT("T")),0.f);
    Boats.Reset(); Collection=nullptr; LastInstance.Reset(); Super::Deinitialize();
}
