#include "PBMarketScatterBox.h"
#include "Components/BoxComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Math/Box2D.h"
#include "Modules/ModuleManager.h"
#if WITH_EDITOR
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetRegistry/AssetData.h"
#include "EngineUtils.h"
#include "MeshDescription.h"
#endif

APBMarketScatterBox::APBMarketScatterBox()
{
 PrimaryActorTick.bCanEverTick = false;
 ScatterBox = CreateDefaultSubobject<UBoxComponent>(TEXT("ScatterBox"));
 SetRootComponent(ScatterBox);
 ScatterBox->InitBoxExtent(HalfExtent);
 ScatterBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
 ScatterBox->SetGenerateOverlapEvents(false);
 ScatterBox->SetCanEverAffectNavigation(false);
 ScatterBox->SetHiddenInGame(true);
 ScatterBox->ShapeColor = FColor(255,190,45);
 AllowedNames = {
  FName(TEXT("SM_Basket_Arch_Handle_Empty")),
  FName(TEXT("SM_Basket_Basil")),
  FName(TEXT("SM_Basket_Bread")),
  FName(TEXT("SM_Basket_Garlic")),
  FName(TEXT("SM_Basket_Greens")),
  FName(TEXT("SM_Basket_MixedProduce")),
  FName(TEXT("SM_Basket_Olives")),
  FName(TEXT("SM_Basket_Onions")),
  FName(TEXT("SM_Basket_Rosemary")),
  FName(TEXT("SM_Basket_Round_Low_Empty")),
  FName(TEXT("SM_Basket_Round_Tall_Empty")),
  FName(TEXT("SM_Basket_Tray_Shallow_Empty")),
  FName(TEXT("SM_Crate_Apples")),
  FName(TEXT("SM_Crate_Eggplants")),
  FName(TEXT("SM_Crate_Large_Empty")),
  FName(TEXT("SM_Crate_Lemons")),
  FName(TEXT("SM_Crate_MixedProduce")),
  FName(TEXT("SM_Crate_Onions")),
  FName(TEXT("SM_Crate_Pears")),
  FName(TEXT("SM_Crate_Peppers")),
  FName(TEXT("SM_Crate_Small_Empty")),
  FName(TEXT("SM_Crate_Tomatoes")),
  FName(TEXT("SM_FishTray_Empty")),
  FName(TEXT("SM_FishTray_Fresh")),
  FName(TEXT("SM_FishTray_Fried")),
  FName(TEXT("SM_Tray_DriedHerbs")),
  FName(TEXT("SM_Tray_DriedPeppers")),
  FName(TEXT("SM_Tray_DriedTomatoes")),
  FName(TEXT("SM_Tray_Grapes")),
  FName(TEXT("SM_Tray_Olives")),
  FName(TEXT("SM_Tray_Tomatoes"))
 };
}

#if WITH_EDITOR
namespace {
 const FName GeneratedTag(TEXT("PBMarketScatter.Generated"));
 bool IsEditorActor(const AActor* A) { return !IsRunningCommandlet() && IsValid(A) && !A->HasAnyFlags(RF_ClassDefaultObject | RF_ArchetypeObject) && A->GetWorld() && A->GetWorld()->WorldType == EWorldType::Editor; }
 // Accept exact asset names, FBX showcase prefixes and numeric import suffixes.
 bool NameMatches(FString Actual, const FString& Wanted) {
  if (Actual.Equals(Wanted, ESearchCase::IgnoreCase) || Actual.EndsWith(TEXT("_") + Wanted, ESearchCase::IgnoreCase)) return true;
  int32 Sep = INDEX_NONE;
  if (Actual.FindLastChar(TCHAR('_'), Sep) && Actual.Mid(Sep+1).IsNumeric()) { Actual.LeftInline(Sep); return Actual.Equals(Wanted, ESearchCase::IgnoreCase) || Actual.EndsWith(TEXT("_") + Wanted, ESearchCase::IgnoreCase); }
  return false;
 }
 double StallHeight(const FString& N) {
  if(NameMatches(N,TEXT("SM_Stall_Corner_L"))) return 235;
  if(NameMatches(N,TEXT("SM_Stall_Flat_Narrow"))) return 231;
  if(NameMatches(N,TEXT("SM_Stall_Flat_Wide"))) return 225;
  if(NameMatches(N,TEXT("SM_Stall_Gable_Narrow"))) return 246;
  if(NameMatches(N,TEXT("SM_Stall_Gable_Wide"))) return 248;
  if(NameMatches(N,TEXT("SM_Stall_Sloped_Narrow"))) return 234.64279263;
  if(NameMatches(N,TEXT("SM_Stall_Sloped_Wide"))) return 237.73044345;
  return 0;
 }
 struct FTri { FVector2D A,B,C; };
 struct FSurface {
  FTransform T;
  FBox2D Bounds = FBox2D(ForceInit);
  TArray<FTri> Triangles;
  double Z=0;
  bool bManual=false;
 };
 double Cross(const FVector2D& A,const FVector2D& B) { return A.X*B.Y-A.Y*B.X; }
 double SegDist(const FVector2D& P,const FVector2D& A,const FVector2D& B) {
  FVector2D D=B-A; double Q=D.SizeSquared(); double T=Q>1.e-9 ? FMath::Clamp(FVector2D::DotProduct(P-A,D)/Q,0.0,1.0):0.0;
  return (P-A-D*T).SizeSquared();
 }
 bool Supported(const FSurface& S,const FVector2D& P,double Tol) {
  if (P.X<S.Bounds.Min.X || P.Y<S.Bounds.Min.Y || P.X>S.Bounds.Max.X || P.Y>S.Bounds.Max.Y) return false;
  if(S.bManual) return true;
  for(const FTri& T:S.Triangles) {
   const double A=Cross(T.B-T.A,P-T.A), B=Cross(T.C-T.B,P-T.B), C=Cross(T.A-T.C,P-T.C);
   if((A>=-1.e-6 && B>=-1.e-6 && C>=-1.e-6)||(A<=1.e-6 && B<=1.e-6 && C<=1.e-6)) return true;
   if(FMath::Min3(SegDist(P,T.A,T.B),SegDist(P,T.B,T.C),SegDist(P,T.C,T.A))<=Tol*Tol) return true;
  } return false;
 }
 // Extract real counter top polygons, not roof or actor collision bounds.
 bool GetSurface(UStaticMesh* Mesh,double Height,FSurface& S) {
  if (!Mesh || Mesh->IsCompiling()) return false;
  const FMeshDescription* D=Mesh->GetMeshDescription(0);
  if(!D) return false;
  FBox Source(ForceInit);
  for(const FVertexID V:D->Vertices().GetElementIDs()) { Source += FVector(D->GetVertexPosition(V)); }
  const FBox Actual=Mesh->GetBounds().GetBox();
  if(!Source.IsValid || !Actual.IsValid || Source.GetSize().GetMin()<=0.01 || Actual.GetSize().GetMin()<=0.01) return false;
  const FVector Scale=Actual.GetSize()/Source.GetSize();
  const double SrcZ=Source.Min.Z+Source.GetSize().Z*95.0/Height;
  const double Tolerance=FMath::Max(0.01,Source.GetSize().Z*0.001);
  S.Z=Actual.Min.Z+Actual.GetSize().Z*95.0/Height;
  for(const FTriangleID ID:D->Triangles().GetElementIDs()) {
   const auto V=D->GetTriangleVertices(ID);
   if(V.Num()!=3) continue;
   FVector P[3]; bool bPlane=true;
   for(int I=0;I<3;++I) { FVector Src(D->GetVertexPosition(V[I])); if(FMath::Abs(Src.Z-SrcZ)>Tolerance) bPlane=false; P[I]=Actual.Min+(Src-Source.Min)*Scale; }
   if(!bPlane) continue;
   FTri T{FVector2D(P[0].X,P[0].Y),FVector2D(P[1].X,P[1].Y),FVector2D(P[2].X,P[2].Y)};
   if(FMath::Abs(Cross(T.B-T.A,T.C-T.A))<0.01) continue;
   S.Triangles.Add(T); S.Bounds+=T.A; S.Bounds+=T.B; S.Bounds+=T.C;
  }
  return S.Triangles.Num()>0;
 }
 bool InVolume(const FTransform& BoxT,const FVector& Ext,const FVector& P) {
  const FVector L=BoxT.InverseTransformPosition(P);
  return FMath::Abs(L.X)<=Ext.X+0.01 && FMath::Abs(L.Y)<=Ext.Y+0.01 && FMath::Abs(L.Z)<=Ext.Z+0.01;
 }
 struct FPlaced { UStaticMesh* Mesh; FTransform T; FBox B; };
}
#endif

void APBMarketScatterBox::OnConstruction(const FTransform& Transform)
{
 Super::OnConstruction(Transform);
 ScatterBox->SetBoxExtent(FVector(FMath::Max(1.0,HalfExtent.X),FMath::Max(1.0,HalfExtent.Y),FMath::Max(1.0,HalfExtent.Z)),false);
#if WITH_EDITOR
 if(bAutoRefresh && IsEditorActor(this)) { RefreshScatter(); }
#endif
}
#if WITH_EDITOR
void APBMarketScatterBox::PostEditMove(bool bFinished)
{
 Super::PostEditMove(bFinished);
 if(bFinished && bAutoRefresh && IsEditorActor(this)) { RefreshScatter(); }
}
#endif
void APBMarketScatterBox::ClearScatter()
{
#if WITH_EDITOR
 if(!IsEditorActor(this)) return;
 Modify();
 TArray<UInstancedStaticMeshComponent*> Old;
 GetComponents<UInstancedStaticMeshComponent>(Old);
 for(UInstancedStaticMeshComponent* C:Old) {
  if(IsValid(C)&&C->ComponentHasTag(GeneratedTag)) { C->Modify(); RemoveInstanceComponent(C); C->DestroyComponent(); }
 }
 PlacedProps=0; Status=TEXT("Cleared. Refresh Scatter to generate again."); MarkPackageDirty();
#endif
}
void APBMarketScatterBox::RandomizeScatter()
{
#if WITH_EDITOR
 if(!IsEditorActor(this)) return;
 Modify(); Seed = Seed==MAX_int32 ? 0 : Seed+1; RefreshScatter();
#endif
}
void APBMarketScatterBox::RefreshScatter()
{
#if WITH_EDITOR
 if(!IsEditorActor(this)||bBuilding) return;
 TGuardValue<bool> Guard(bBuilding,true);
 if(GetActorScale3D().GetAbsMin()<0.001 || GetActorQuat().GetUpVector().Z<0.999) { Status=TEXT("Keep scatter box upright; use positive X/Y/Z scale and yaw only."); return; }
 // Do not generate for blueprint class defaults or in Play/Simulate.
 const FTransform BoxT=ScatterBox->GetComponentTransform();
 const FVector Ext=ScatterBox->GetUnscaledBoxExtent();
 TArray<UStaticMesh*> Pool;
 FAssetRegistryModule& ARM=FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));
 TArray<FAssetData> Assets;
 ARM.Get().GetAssetsByClass(UStaticMesh::StaticClass()->GetClassPathName(),Assets,false);
 Assets.Sort([](const FAssetData& A,const FAssetData& B){return A.PackageName.ToString()<B.PackageName.ToString();});
 for(const FName& Wanted:AllowedNames) {
  const FString N=Wanted.ToString();
  if(!bIncludeEmptyContainers && N.Contains(TEXT("Empty"))) continue;
  for(const FAssetData& A:Assets) {
   if(!SearchRoot.IsEmpty() && !A.PackageName.ToString().StartsWith(SearchRoot+TEXT("/"))) continue;
   if(NameMatches(A.AssetName.ToString(),N)) {
    if(UStaticMesh* M=Cast<UStaticMesh>(A.GetAsset())) { if(!M->IsCompiling()) { Pool.AddUnique(M); break; } }
   }
  }
 }
 for(UStaticMesh* M:ExtraMeshes) { if(IsValid(M)&&!M->IsCompiling()) Pool.AddUnique(M); }
 FoundAssets=Pool.Num(); FoundStalls=0;
 if(Pool.IsEmpty()) { Status=TEXT("No matching imported meshes. Import props individually or use Extra Meshes, then Refresh Scatter."); return; }
 TArray<FSurface> Surfaces;
 if(bAutoDetectStalls) {
  TMap<UStaticMesh*,FSurface> SurfaceCache;
  TSet<UStaticMesh*> FailedMeshes;
  for(TActorIterator<AActor> It(GetWorld());It;++It) {
   AActor* A=*It; if(!IsValid(A)||A==this||A->IsA<APBMarketScatterBox>()) continue;
   TArray<UStaticMeshComponent*> Comps; A->GetComponents<UStaticMeshComponent>(Comps);
   for(UStaticMeshComponent* C:Comps) {
    if(!IsValid(C)||!C->GetStaticMesh()) continue;
    UStaticMesh* M=C->GetStaticMesh(); const double H=StallHeight(M->GetName()); if(H<=0) continue;
    if(FailedMeshes.Contains(M)) continue;
    if(!SurfaceCache.Contains(M)) { FSurface Temp; if(!GetSurface(M,H,Temp)) { FailedMeshes.Add(M); continue; } SurfaceCache.Add(M,MoveTemp(Temp)); }
    const FSurface& Template=SurfaceCache.FindChecked(M);
    UInstancedStaticMeshComponent* ISM=Cast<UInstancedStaticMeshComponent>(C);
    const int32 Count=ISM?ISM->GetInstanceCount():1;
    for(int32 I=0;I<Count;++I) {
     FSurface S=Template;
     if(ISM) { if(!ISM->GetInstanceTransform(I,S.T,true)) continue; } else S.T=C->GetComponentTransform();
     if(S.T.GetScale3D().GetAbsMin()<0.001 || S.T.GetRotation().GetUpVector().Z<0.999) continue;
     FBox WorldBounds(ForceInit);
     for(int X=0;X<2;++X)for(int Y=0;Y<2;++Y)WorldBounds+=BoxT.InverseTransformPosition(S.T.TransformPosition(FVector(X?S.Bounds.Max.X:S.Bounds.Min.X,Y?S.Bounds.Max.Y:S.Bounds.Min.Y,S.Z)));
     if(WorldBounds.Max.X< -Ext.X || WorldBounds.Min.X>Ext.X || WorldBounds.Max.Y< -Ext.Y || WorldBounds.Min.Y>Ext.Y || WorldBounds.Max.Z< -Ext.Z || WorldBounds.Min.Z>Ext.Z) continue;
     Surfaces.Add(MoveTemp(S));
    }
   }
  }
  FoundStalls=Surfaces.Num();
 } else {
  FSurface S; S.bManual=true; S.T=FTransform(BoxT.GetRotation(),BoxT.GetLocation(),FVector::OneVector);
  const FVector E=Ext*BoxT.GetScale3D().GetAbs(); S.Bounds=FBox2D(FVector2D(-E.X,-E.Y),FVector2D(E.X,E.Y)); S.Z=-E.Z+ManualSurfaceOffset; Surfaces.Add(S);
 }
 if(Surfaces.IsEmpty()) { ClearScatter(); Status=TEXT("No supported counter inside box. Cover the tabletop height, or use manual plane mode."); return; }
 uint32 Hash=HashCombine(GetTypeHash(GetFName()),GetTypeHash(Seed));
 if(bReseedOnMove) { const FVector P=BoxT.GetLocation(), E=Ext*BoxT.GetScale3D().GetAbs(); const double Values[]={P.X,P.Y,P.Z,E.X,E.Y,E.Z,BoxT.Rotator().Yaw}; for(double V:Values) Hash=HashCombine(Hash,GetTypeHash(FMath::RoundToInt(V))); }
 FRandomStream R(static_cast<int32>(Hash));
 TArray<FPlaced> Out;
 const int Limit=FMath::Clamp(MaxProps,1,2000);
 const double GapCM=FMath::Max(0.f,Gap), Margin=FMath::Max(0.f,EdgeMargin), Scale=FMath::Clamp(PropScale,0.05f,5.f);
 // Respect other scatter boxes as occupied space (without editing their contents).
 TArray<FBox> Occupied;
 for(TActorIterator<APBMarketScatterBox> It(GetWorld());It;++It) {
  if(*It==this) continue;
  TArray<UInstancedStaticMeshComponent*> Cs; It->GetComponents<UInstancedStaticMeshComponent>(Cs);
  for(UInstancedStaticMeshComponent* C:Cs) if(C->ComponentHasTag(GeneratedTag)&&C->GetStaticMesh()) {
   for(int32 I=0;I<C->GetInstanceCount();++I) { FTransform T; if(C->GetInstanceTransform(I,T,true)) Occupied.Add(C->GetStaticMesh()->GetBounds().GetBox().TransformBy(T)); }
  }
 }
 for(const FSurface& S:Surfaces) {
  if(Out.Num()>=Limit) break;
  const FVector SS=S.T.GetScale3D().GetAbs();
  const double Area=S.Bounds.GetArea()*SS.X*SS.Y;
  // Fill until target approximate footprint coverage or rejection budget is reached.
  double Filled=0; const double Target=Area*FMath::Clamp(Density,0.1f,1.f)*0.74;
  const double Yaw=S.T.Rotator().Yaw;
  for(int32 Attempt=0;Attempt<500 && Filled<Target && Out.Num()<Limit;++Attempt) {
   UStaticMesh* M=Pool[R.RandRange(0,Pool.Num()-1)]; const FBox B=M->GetBounds().GetBox();
   if(!B.IsValid||B.GetSize().GetMin()<0.1) continue;
   const double Spin=R.FRandRange(-RandomYaw,RandomYaw)+(R.RandRange(0,1)?180.0:0.0);
   const FQuat Q=FRotator(0,Yaw+Spin,0).Quaternion();
   const FVector2D XY(R.FRandRange(S.Bounds.Min.X,S.Bounds.Max.X),R.FRandRange(S.Bounds.Min.Y,S.Bounds.Max.Y));
   const FVector SurfaceP=S.T.TransformPosition(FVector(XY.X,XY.Y,S.Z));
   const FVector Center=B.GetCenter();
   FVector Origin=SurfaceP-Q.RotateVector(FVector(Center.X*Scale,Center.Y*Scale, B.Min.Z*Scale)); Origin.Z+=0.4;
   const FTransform T(Q,Origin,FVector(Scale));
   const FBox WB=B.TransformBy(T);
   // Check physical footprint plus edge margin against the real plank geometry.
   bool Fits=true;
   for(int X=0;X<5 && Fits;++X) for(int Y=0;Y<5 && Fits;++Y) {
    const FVector Local(FMath::Lerp(B.Min.X-Margin/Scale,B.Max.X+Margin/Scale,X/4.0),FMath::Lerp(B.Min.Y-Margin/Scale,B.Max.Y+Margin/Scale,Y/4.0),B.Min.Z);
    const FVector P=T.TransformPosition(Local); const FVector L=S.T.InverseTransformPosition(P);
    if(!Supported(S,FVector2D(L.X,L.Y),0.65)||!InVolume(BoxT,Ext,P)) Fits=false;
   }
   if(!Fits) continue;
   const FBox Test=WB.ExpandBy(FVector(GapCM*0.5,GapCM*0.5,0));
   for(const FBox& Other:Occupied) { if(Test.Intersect(Other.ExpandBy(FVector(GapCM*0.5,GapCM*0.5,0)))) { Fits=false;break; } }
   if(!Fits) continue;
   Occupied.Add(WB); Out.Add(FPlaced{M,T,WB}); Filled+=B.GetSize().X*B.GetSize().Y*Scale*Scale;
  }
 }
 ClearScatter();
 TMap<UStaticMesh*,UInstancedStaticMeshComponent*> Groups;
 for(const FPlaced& P:Out) {
  UInstancedStaticMeshComponent*& C=Groups.FindOrAdd(P.Mesh);
  if(!C) {
   C=NewObject<UInstancedStaticMeshComponent>(this,NAME_None,RF_Transactional);
   C->ComponentTags.Add(GeneratedTag); C->SetStaticMesh(P.Mesh); C->SetMobility(EComponentMobility::Movable);
   C->SetupAttachment(ScatterBox); C->SetAbsolute(false,false,true); C->SetRelativeScale3D(FVector::OneVector);
   C->SetCollisionProfileName(bEnablePropCollision?FName(TEXT("BlockAll")):FName(TEXT("NoCollision")));
   C->SetCollisionEnabled(bEnablePropCollision?ECollisionEnabled::QueryAndPhysics:ECollisionEnabled::NoCollision);
   C->SetGenerateOverlapEvents(false); C->SetCanEverAffectNavigation(false);
   AddInstanceComponent(C); C->RegisterComponent();
  }
  C->AddInstance(P.T,true);
 }
 PlacedProps=Out.Num(); Status=FString::Printf(TEXT("%d props | %d asset types | %d counters. Save All."),PlacedProps,FoundAssets,FoundStalls);
 if(!PlacedProps) Status+=TEXT(" No fit: enlarge box, reduce Prop Scale or Edge Margin, or check mesh import scale.");
 MarkPackageDirty();
#endif
}
IMPLEMENT_MODULE(FDefaultModuleImpl,PBMarketScatter)
