#pragma once
#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "PBBoatWaterSubsystem.generated.h"
class UMaterialParameterCollection;
class UMaterialParameterCollectionInstance;
class UStaticMeshComponent;
namespace PBBoatWater {
    inline constexpr int32 Slots = 16;
    inline constexpr const TCHAR* CollectionPath = TEXT("/Game/RAUL/Materials/PortoBelluno_BoatWaterV4/MPC_PBBoatWaterV4.MPC_PBBoatWaterV4");
    inline FName Param(int32 Slot, const TCHAR* Suffix) { return FName(*FString::Printf(TEXT("PB%02d_%s"), Slot, Suffix)); }
}
UCLASS()
class PBBOATWATER_API UPBBoatWaterSubsystem : public UTickableWorldSubsystem {
    GENERATED_BODY()
public:
    virtual void Tick(float DeltaTime) override;
    virtual TStatId GetStatId() const override { RETURN_QUICK_DECLARE_CYCLE_STAT(UPBBoatWaterSubsystem, STATGROUP_Tickables); }
    virtual bool IsTickableInEditor() const override { return true; }
    virtual bool IsTickableWhenPaused() const override { return true; }
    virtual bool DoesSupportWorldType(EWorldType::Type WorldType) const override;
    virtual void Deinitialize() override;
private:
    UPROPERTY(Transient) TObjectPtr<UMaterialParameterCollection> Collection;
    TWeakObjectPtr<UMaterialParameterCollectionInstance> LastInstance;
    struct FBoat { TWeakObjectPtr<UStaticMeshComponent> Component; int32 Type = 0; };
    TArray<FBoat> Boats;
    struct FSlot { int32 Type = -1; FLinearColor O=FLinearColor::Black, X=FLinearColor::Black, Y=FLinearColor::Black, Z=FLinearColor::Black; };
    FSlot Last[PBBoatWater::Slots];
    float ScanTimer = 0.f;
    double NextLoad = 0.;
    double NextRefresh = 0.;
    bool bWarned = false;
    void Scan();
};
