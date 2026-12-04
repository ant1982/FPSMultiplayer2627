#include "PBBoatMotionActors.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SplineComponent.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_MODULE(FDefaultModuleImpl, PBBoatMotion)

APBBoatMotionBase::APBBoatMotionBase()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = true;
    PrimaryActorTick.bAllowTickOnDedicatedServer = false;
    PrimaryActorTick.TickGroup = TG_PrePhysics;
    bReplicates = false;
    SetReplicateMovement(false);
    BoatRoot = CreateDefaultSubobject<USceneComponent>(TEXT("BoatRoot"));
    SetRootComponent(BoatRoot);
    BoatRoot->SetMobility(EComponentMobility::Movable);
    MovementPivot = CreateDefaultSubobject<USceneComponent>(TEXT("MovementPivot"));
    MovementPivot->SetupAttachment(BoatRoot);
    MovementPivot->SetMobility(EComponentMobility::Movable);
    WavePivot = CreateDefaultSubobject<USceneComponent>(TEXT("WavePivot"));
    WavePivot->SetupAttachment(MovementPivot);
    WavePivot->SetMobility(EComponentMobility::Movable);
    BoatMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoatMesh"));
    BoatMesh->SetupAttachment(WavePivot);
    BoatMesh->SetMobility(EComponentMobility::Movable);
    BoatMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BoatMesh->SetGenerateOverlapEvents(false);
    BoatMesh->SetSimulatePhysics(false);
}
void APBBoatMotionBase::BeginPlay()
{
    Super::BeginPlay();
    const FVector P = GetActorLocation();
    AutoPhase = FMath::Fmod(P.X*0.013 + P.Y*0.017 + P.Z*0.007, 2.0*PI);
}
double APBBoatMotionBase::MotionTime() const
{
    const UWorld* W = GetWorld();
    if (!W) return 0.0;
    if (const AGameStateBase* GS = W->GetGameState()) return GS->GetServerWorldTimeSeconds();
    return W->GetTimeSeconds();
}
void APBBoatMotionBase::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const double T = MotionTime();
    UpdateRoute(T);
    UpdateWaves(T);
}
void APBBoatMotionBase::UpdateWaves(double T)
{
    if (!bEnableWaves)
    {
        WavePivot->SetRelativeLocationAndRotation(FVector::ZeroVector, FRotator::ZeroRotator);
        return;
    }
    const double A = T * FMath::Max(0.f, BobbingSpeed) + PhaseOffset + (bAutoPhase ? AutoPhase : 0.0);
    const double Z = BobbingHeight * FMath::Sin(A);
    const double Roll = RollAngle * FMath::Sin(A * 0.83 + 0.7);
    const double Pitch = PitchAngle * FMath::Sin(A * 1.17 + 1.4);
    WavePivot->SetRelativeLocationAndRotation(FVector(0,0,Z), FRotator(Pitch,0,Roll));
}
APBPatrolBoat::APBPatrolBoat()
{
    BoatSpline = CreateDefaultSubobject<USplineComponent>(TEXT("BoatSpline"));
    BoatSpline->SetupAttachment(BoatRoot);
    BoatSpline->SetMobility(EComponentMobility::Movable);
    BoatSpline->ClearSplinePoints(false);
    // A starter oval: first point is the boat's initial location. No duplicate endpoint.
    const FVector Points[] = { FVector(0,0,0), FVector(800,600,0), FVector(0,1200,0), FVector(-800,600,0) };
    for (const FVector& P : Points) BoatSpline->AddSplinePoint(P, ESplineCoordinateSpace::Local, false);
    for (int32 I=0; I<UE_ARRAY_COUNT(Points); ++I) BoatSpline->SetSplinePointType(I, ESplinePointType::Curve, false);
    BoatSpline->SetClosedLoop(true, true);
    BoatSpline->SetDrawDebug(true);
}
void APBPatrolBoat::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    // Never rebuild or copy spline points: keep edits specific to this placed instance.
    if (!BoatSpline->IsClosedLoop()) BoatSpline->SetClosedLoop(true, true);
    ApplyRoutePose(StartDistance);
}
void APBPatrolBoat::BeginPlay()
{
    Super::BeginPlay();
    if (!BoatSpline->IsClosedLoop()) BoatSpline->SetClosedLoop(true, true);
    UpdateRoute(MotionTime());
}
void APBPatrolBoat::UpdateRoute(double T)
{
    const double Direction = bReverseDirection ? -1.0 : 1.0;
    const double Distance = StartDistance + (bEnableTravel ? T * FMath::Max(0.f, BoatSpeed) * Direction : 0.0);
    ApplyRoutePose(Distance);
}
void APBPatrolBoat::ApplyRoutePose(double Distance)
{
    if (BoatSpline->GetNumberOfSplinePoints() < 2) return;
    const double Length = BoatSpline->GetSplineLength();
    if (Length <= KINDA_SMALL_NUMBER || !FMath::IsFinite(Distance)) return;
    double D = FMath::Fmod(Distance, Length);
    if (D < 0.0) D += Length;
    const FVector P = BoatSpline->GetLocationAtDistanceAlongSpline(static_cast<float>(D), ESplineCoordinateSpace::World);
    FVector Tangent = BoatSpline->GetDirectionAtDistanceAlongSpline(static_cast<float>(D), ESplineCoordinateSpace::World);
    if (bReverseDirection) Tangent *= -1.0;
    const FRotator R(0.0, Tangent.Rotation().Yaw + HeadingOffsetDegrees, 0.0);
    MovementPivot->SetWorldLocationAndRotation(P + FVector(0,0,WaterlineOffset), R);
}
