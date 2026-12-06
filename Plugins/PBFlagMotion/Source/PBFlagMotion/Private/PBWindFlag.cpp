#include "PBWindFlag.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Modules/ModuleManager.h"

APBWindFlag::APBWindFlag()
{
    PrimaryActorTick.bCanEverTick = false;
    FlagMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FlagMesh"));
    SetRootComponent(FlagMesh);
    FlagMesh->SetMobility(EComponentMobility::Movable);
    FlagMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    FlagMesh->SetGenerateOverlapEvents(false);
    FlagMesh->SetBoundsScale(2.0f);
}
void APBWindFlag::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    RefreshWind();
}
void APBWindFlag::BeginPlay()
{
    Super::BeginPlay();
    RefreshWind();
}
#if WITH_EDITOR
void APBWindFlag::PostEditMove(bool bFinished)
{
    Super::PostEditMove(bFinished);
    if (bFinished) { RefreshWind(); }
}
#endif
void APBWindFlag::RefreshWind()
{
    if (!FlagMesh || IsTemplate()) { return; }
    if (FlagAsset && FlagMesh->GetStaticMesh() != FlagAsset) { FlagMesh->SetStaticMesh(FlagAsset); }
    UStaticMesh* Mesh = FlagMesh->GetStaticMesh();
    if (!Mesh) { return; }
    // The supplied flags hang down local Z. Their narrow horizontal bounds axis is the cloth normal.
    const FVector Extent = Mesh->GetBounds().BoxExtent;
    const bool bNormalX = Extent.X < Extent.Y;
    const FVector LocalNormal = bNormalX ? FVector::ForwardVector : FVector::RightVector;
    const FVector LocalSide = bNormalX ? FVector::RightVector : FVector::ForwardVector;
    const float Angle = FMath::DegreesToRadians(FMath::Clamp(WindDirection, -180.0f, 180.0f));
    const FVector LocalWind = LocalNormal * FMath::Cos(Angle) + LocalSide * FMath::Sin(Angle);
    const FTransform T = FlagMesh->GetComponentTransform();
    const FVector Wind = T.TransformVectorNoScale(LocalWind).GetSafeNormal();
    const FVector Up = T.TransformVectorNoScale(FVector::UpVector).GetSafeNormal();
    const FVector L = GetActorLocation();
    const double PhaseHash = FMath::Frac(FMath::Sin(L.X*0.013 + L.Y*0.017 + L.Z*0.019)*43758.5453);
    const float Phase = PhaseOffset + (bRandomPhase ? float(PhaseHash * 6.283185307) : 0.0f);
    const float Scale = bScaleWindWithFlag ? float(FMath::Abs(T.GetScale3D().Z)) : 1.0f;
    const float Amp = bWindEnabled ? FMath::Clamp(WindStrength * Scale, 0.0f, 110.0f) : 0.0f;
    const float Values[] = {
        Amp, FMath::Clamp(WindSpeed,0.0f,5.0f), FMath::Clamp(Flutter,0.0f,1.0f), Phase,
        float(Wind.X), float(Wind.Y), float(Wind.Z), float(Up.X), float(Up.Y), float(Up.Z),
        bNormalX ? 1.0f : 0.0f, float(FMath::Max(bNormalX ? Extent.Y : Extent.X, 1.0))
    };
    // Default custom primitive data is serialized with the component (no transient MIDs).
    for (int32 i=0; i<UE_ARRAY_COUNT(Values); ++i)
    {
        FlagMesh->SetDefaultCustomPrimitiveDataFloat(i, Values[i]);
        FlagMesh->SetCustomPrimitiveDataFloat(i, Values[i]);
    }
}
IMPLEMENT_MODULE(FDefaultModuleImpl, PBFlagMotion)
