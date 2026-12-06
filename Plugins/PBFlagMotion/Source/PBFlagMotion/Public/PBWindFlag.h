#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PBWindFlag.generated.h"
class UStaticMesh;
class UStaticMeshComponent;

UCLASS(Blueprintable)
class PBFLAGMOTION_API APBWindFlag : public AActor
{
    GENERATED_BODY()
public:
    APBWindFlag();
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Flag")
    TObjectPtr<UStaticMeshComponent> FlagMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Flag")
    TObjectPtr<UStaticMesh> FlagAsset;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Flag|Wind")
    bool bWindEnabled = true;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Flag|Wind", meta=(ClampMin="0", ClampMax="100", UIMin="0", UIMax="45", Units="cm"))
    float WindStrength = 18.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Flag|Wind", meta=(ClampMin="0", ClampMax="5", UIMin="0", UIMax="3"))
    float WindSpeed = 0.85f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Flag|Wind", meta=(ClampMin="0", ClampMax="1"))
    float Flutter = 0.28f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Flag|Wind", meta=(ClampMin="-180", ClampMax="180", Units="deg"))
    float WindDirection = 0.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Flag|Wind")
    bool bRandomPhase = true;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Flag|Wind", meta=(UIMin="0", UIMax="6.283185"))
    float PhaseOffset = 0.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Flag|Wind")
    bool bScaleWindWithFlag = true;
    UFUNCTION(BlueprintCallable, CallInEditor, Category="Flag|Wind")
    void RefreshWind();
    virtual void OnConstruction(const FTransform& Transform) override;
    virtual void BeginPlay() override;
#if WITH_EDITOR
    virtual void PostEditMove(bool bFinished) override;
#endif
};
