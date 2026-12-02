#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PatrolPoint.generated.h"

// Forward Declarations
class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class TPPSTARTERPROJECT_API APatrolPoint : public AActor
{
	GENERATED_BODY()
	
public:	
	APatrolPoint();
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Action)
	TObjectPtr<APatrolPoint> NextPatrolPoint;


protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Action)
	TObjectPtr<USphereComponent> PatrolPointRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Action)
	TObjectPtr<UStaticMeshComponent> PatrolPointMesh;

};
