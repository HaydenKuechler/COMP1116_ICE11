#pragma once

#include "CoreMinimal.h"
#include "BaseCharacter.h"
#include "GameFramework/Character.h"
#include "EnemyState.h"
#include "Enemy.generated.h"

// Forward Declarations
class AMainCharacter;
class AAIController;
class USphereComponent;
struct FTimerHandle;
class UPawnSensingComponent;

UCLASS()
class TPPSTARTERPROJECT_API AEnemy : public ABaseCharacter
{
	GENERATED_BODY()

public:
	AEnemy();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;


	UFUNCTION(BlueprintCallable, Category = Action)
	void PlayerDetected(AMainCharacter* MainCharacter);

	virtual void GetHit_Implementation(ABaseCharacter* Hitter, const FVector& ImpactPoint) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Components)
	TObjectPtr<UPawnSensingComponent> PawnSensing;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Components)
	TObjectPtr<USphereComponent> ActionRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Properties")
	EEnemyState EnemyState = EEnemyState::EES_Patrolling;

	// Navigation 
	UPROPERTY()
	TObjectPtr<AAIController> EnemyController;

	// Current Patrol Target
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Action)
	TObjectPtr<AActor> PatrolTarget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Action)
	float AcceptanceRadius = 25.0f;

	FTimerHandle PatrolTimer;

	UPROPERTY(EditAnywhere, Category = Action)
	TSubclassOf<AItem> WeaponClass;

	UFUNCTION(BlueprintCallable, Category = Action)
	void PawnSeen(APawn* SeenPawn);

	UFUNCTION(BlueprintCallable, Category = Action)
	void OnActionRadiusOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(BlueprintCallable, Category = Action)
	void OnActionRadiusEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int OtherBodyIndex);


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Properties")
	float SightRadius = 2000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Properties")
	float PeripheralVisionAngle = 45.0f;

	UFUNCTION(BlueprintCallable, Category = Action)
	void EnableDebugView(bool IsEnabled) const;

	FTimerHandle AttackTimer;

	UFUNCTION(BlueprintCallable, Category = Action)
	void Attack();

	UFUNCTION(BlueprintCallable, Category = Action)
	void AttackEnd();

	UPROPERTY(BlueprintReadWrite, Category = Action)
	TObjectPtr<AActor> CombatTarget;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = Action)
	float WarpTargetDistance = 75.0f;

	UFUNCTION(BlueprintCallable, Category = Action)
	FVector GetTranslationWarpTarget();

	UFUNCTION(BlueprintCallable, Category = Action)
	FVector GetRotationWarpTarget();


private:
	void InitializeEnemy();
	void MoveToTarget(const AActor* Target) const;
	void CheckPatrolTarget();
	void PatrolTimerFinished() const;
	void ClearPatrolTimer();
	void StartAttackTimer();
	void ClearAttackTimer();
	void SpawnDefaultWeapon();

};
