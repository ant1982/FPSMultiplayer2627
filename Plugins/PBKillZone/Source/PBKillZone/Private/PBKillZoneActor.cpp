#include "PBKillZoneActor.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/Controller.h"
#include "GameFramework/DamageType.h"
#include "Kismet/GameplayStatics.h"
#include "Modules/ModuleManager.h"

APBKillZoneActor::APBKillZoneActor()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;
    SetReplicateMovement(false);
    Box = CreateDefaultSubobject<UBoxComponent>(TEXT("Box"));
    SetRootComponent(Box);
    Box->InitBoxExtent(FVector(50.0, 50.0, 50.0));
    Box->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Box->SetCollisionObjectType(ECC_WorldDynamic);
    Box->SetCollisionResponseToAllChannels(ECR_Ignore);
    Box->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    Box->SetGenerateOverlapEvents(true);
    Box->SetHiddenInGame(true);
    Box->SetCanEverAffectNavigation(false);
}

void APBKillZoneActor::NotifyActorBeginOverlap(AActor* OtherActor)
{
    Super::NotifyActorBeginOverlap(OtherActor);
    // Never apply damage on a client, even if an actor is locally authoritative.
    if (!HasAuthority() || GetNetMode() == NM_Client || !IsValid(OtherActor))
    {
        return;
    }
    ACharacter* Victim = Cast<ACharacter>(OtherActor);
    if (!IsValid(Victim) || !Victim->IsPlayerControlled())
    {
        return;
    }
    AController* VictimController = Victim->GetController();
    if (!IsValid(VictimController))
    {
        return;
    }
    // Match BP_SpawnProtectedZone: self-inflicted damage, same damage amount
    // and default damage type. Do not destroy the pawn or force a second respawn.
    UGameplayStatics::ApplyDamage(Victim, 10000.0f, VictimController, Victim,
        UDamageType::StaticClass());
}

IMPLEMENT_MODULE(FDefaultModuleImpl, PBKillZone)
