#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PBMarketScatterBox.generated.h"
class UBoxComponent;
class UStaticMesh;
UCLASS(Blueprintable, meta=(DisplayName="PB Market Scatter Box"))
class PBMARKETSCATTER_API APBMarketScatterBox : public AActor
{
 GENERATED_BODY()
public:
 APBMarketScatterBox();
 UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Market|Volume")
 TObjectPtr<UBoxComponent> ScatterBox;
 UPROPERTY(EditAnywhere, Category="Market|Volume", meta=(ClampMin="1", Units="cm"))
 FVector HalfExtent = FVector(150,100,160);
 UPROPERTY(EditAnywhere, Category="Market|Volume")
 bool bAutoDetectStalls = true;
 UPROPERTY(EditAnywhere, Category="Market|Volume", meta=(EditCondition="!bAutoDetectStalls", Units="cm"))
 float ManualSurfaceOffset = 0;
 UPROPERTY(EditAnywhere, Category="Market|Assets")
 TArray<FName> AllowedNames;
 UPROPERTY(EditAnywhere, Category="Market|Assets")
 FString SearchRoot = TEXT("/Game");
 UPROPERTY(EditAnywhere, Category="Market|Assets")
 TArray<TObjectPtr<UStaticMesh>> ExtraMeshes;
 UPROPERTY(EditAnywhere, Category="Market|Assets")
 bool bIncludeEmptyContainers = true;
 UPROPERTY(EditAnywhere, Category="Market|Placement", meta=(ClampMin="0.1", ClampMax="1.0"))
 float Density = 0.80f;
 UPROPERTY(EditAnywhere, Category="Market|Placement", meta=(ClampMin="0", Units="cm"))
 float Gap = 3.0f;
 UPROPERTY(EditAnywhere, Category="Market|Placement", meta=(ClampMin="0", Units="cm"))
 float EdgeMargin = 7.0f;
 UPROPERTY(EditAnywhere, Category="Market|Placement", meta=(ClampMin="0.05", ClampMax="5.0"))
 float PropScale = 0.8f;
 UPROPERTY(EditAnywhere, Category="Market|Placement", meta=(ClampMin="0", ClampMax="90"))
 float RandomYaw = 18.0f;
 UPROPERTY(EditAnywhere, Category="Market|Placement", meta=(ClampMin="1", ClampMax="2000"))
 int32 MaxProps = 250;
 UPROPERTY(EditAnywhere, Category="Market|Placement")
 bool bEnablePropCollision = false;
 UPROPERTY(EditAnywhere, Category="Market|Random")
 int32 Seed = 0;
 UPROPERTY(EditAnywhere, Category="Market|Random")
 bool bReseedOnMove = true;
 UPROPERTY(EditAnywhere, Category="Market|Random")
 bool bAutoRefresh = true;
 UPROPERTY(VisibleInstanceOnly, Category="Market|Status")
 int32 FoundAssets = 0;
 UPROPERTY(VisibleInstanceOnly, Category="Market|Status")
 int32 FoundStalls = 0;
 UPROPERTY(VisibleInstanceOnly, Category="Market|Status")
 int32 PlacedProps = 0;
 UPROPERTY(VisibleInstanceOnly, Category="Market|Status")
 FString Status;
 UFUNCTION(CallInEditor, Category="Market|Actions")
 void RefreshScatter();
 UFUNCTION(CallInEditor, Category="Market|Actions")
 void RandomizeScatter();
 UFUNCTION(CallInEditor, Category="Market|Actions")
 void ClearScatter();
 virtual void OnConstruction(const FTransform& Transform) override;
#if WITH_EDITOR
 virtual void PostEditMove(bool bFinished) override;
#endif
private:
 bool bBuilding = false;
};
