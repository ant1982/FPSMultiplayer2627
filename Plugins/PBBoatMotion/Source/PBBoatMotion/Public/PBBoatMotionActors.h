#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PBBoatMotionActors.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class USplineComponent;

UCLASS(Abstract, Blueprintable)
class PBBOATMOTION_API APBBoatMotionBase : public AActor
{
    GENERATED_BODY()
public:
    APBBoatMotionBase();
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Boat|Components")
    TObjectPtr<USceneComponent> BoatRoot;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Boat|Components")
    TObjectPtr<USceneComponent> MovementPivot;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Boat|Components")
    TObjectPtr<USceneComponent> WavePivot;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Boat|Components")
    TObjectPtr<UStaticMeshComponent> BoatMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boat|Waves")
    bool bEnableWaves = true;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boat|Waves", meta=(ClampMin="0", Units="cm"))
    float BobbingHeight = 4.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boat|Waves", meta=(ClampMin="0"))
    float BobbingSpeed = 0.8f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boat|Waves", meta=(ClampMin="0", ClampMax="45"))
    float RollAngle = 2.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boat|Waves", meta=(ClampMin="0", ClampMax="45"))
    float PitchAngle = 1.5f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boat|Waves")
    bool bAutoPhase = true;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boat|Waves")
    float PhaseOffset = 0.0f;
    virtual void Tick(float DeltaSeconds) override;
protected:
    virtual void BeginPlay() override;
    double MotionTime() const;
    virtual void UpdateRoute(double TimeSeconds) {}
    void UpdateWaves(double TimeSeconds);
private:
    double AutoPhase = 0.0;
};

UCLASS(Blueprintable)
class PBBOATMOTION_API APBDockedBoat : public APBBoatMotionBase
{
    GENERATED_BODY()
};

UCLASS(Blueprintable)
class PBBOATMOTION_API APBPatrolBoat : public APBBoatMotionBase
{
    GENERATED_BODY()
public:
    APBPatrolBoat();
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Boat|Components")
    TObjectPtr<USplineComponent> BoatSpline;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boat|Route")
    bool bEnableTravel = true;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boat|Route", meta=(ClampMin="0"))
    float BoatSpeed = 150.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boat|Route", meta=(ClampMin="0", Units="cm"))
    float StartDistance = 0.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boat|Route")
    bool bReverseDirection = false;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boat|Route", meta=(Units="cm"))
    float WaterlineOffset = 0.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Boat|Route")
    float HeadingOffsetDegrees = 0.0f;
    virtual void OnConstruction(const FTransform& Transform) override;
protected:
    virtual void BeginPlay() override;
    virtual void UpdateRoute(double TimeSeconds) override;
private:
    void ApplyRoutePose(double Distance);
};
