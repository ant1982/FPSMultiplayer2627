#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PBKillZoneActor.generated.h"

class UBoxComponent;

UCLASS(Blueprintable)
class PBKILLZONE_API APBKillZoneActor : public AActor
{
    GENERATED_BODY()
public:
    APBKillZoneActor();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Kill Zone")
    TObjectPtr<UBoxComponent> Box;

protected:
    virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
};
