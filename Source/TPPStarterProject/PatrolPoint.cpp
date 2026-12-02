#include "PatrolPoint.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"


APatrolPoint::APatrolPoint()
{
 	
	PrimaryActorTick.bCanEverTick = true;

	PatrolPointRadius = CreateDefaultSubobject<USphereComponent>(TEXT("PatrolPointRadius"));
	PatrolPointRadius->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	PatrolPointRadius->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	PatrolPointRadius->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	PatrolPointRadius->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldDynamic, ECollisionResponse::ECR_Overlap);
	PatrolPointRadius->SetGenerateOverlapEvents(true);
	PatrolPointRadius->SetSphereRadius(100.0f);
	SetRootComponent(PatrolPointRadius);

	PatrolPointMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PatrolPointMesh"));
	PatrolPointMesh->SetCollisionObjectType(ECollisionChannel::ECC_WorldStatic);
	PatrolPointMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PatrolPointMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	PatrolPointMesh->SetupAttachment(GetRootComponent());

}

void APatrolPoint::BeginPlay()
{
	Super::BeginPlay();
	
}

void APatrolPoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

