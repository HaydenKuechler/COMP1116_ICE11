#include "Enemy.h"

#include "AIController.h"
#include "Components/SphereComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MainCharacter.h"
#include "PatrolPoint.h"
#include "Item.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/PawnSensingComponent.h"


AEnemy::AEnemy()
{
 	PrimaryActorTick.bCanEverTick = true;

	PawnSensing = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensing"));
	PawnSensing->SightRadius = SightRadius;
	PawnSensing->SensingInterval = 0.5f;
	PawnSensing->SetPeripheralVisionAngle(PeripheralVisionAngle);

	ActionRadius = CreateDefaultSubobject<USphereComponent>(TEXT("Action Radius"));
	ActionRadius->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	ActionRadius->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ActionRadius->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	ActionRadius->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);
	ActionRadius->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldDynamic, ECollisionResponse::ECR_Overlap);
	ActionRadius->SetGenerateOverlapEvents(true);
	ActionRadius->SetSphereRadius(200.0f);
	ActionRadius->SetupAttachment(GetRootComponent());

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->MaxWalkSpeed = 125.0f;

	Tags.Add("Enemy");

}

void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	InitializeEnemy();
	CheckPatrolTarget();
}

void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AEnemy::PlayerDetected(AMainCharacter* MainCharacter)
{
	ClearPatrolTimer();
	PatrolTarget = MainCharacter;
	CombatTarget = MainCharacter;
	GetCharacterMovement()->MaxWalkSpeed = 300.0f;
	EnemyState = EEnemyState::EES_Chasing;
	MoveToTarget(MainCharacter);
}

void AEnemy::PawnSeen(APawn* SeenPawn)
{
	if (SeenPawn == nullptr) { return; }
	if (AMainCharacter* MainCharacter = Cast<AMainCharacter>(SeenPawn))
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Detected"));
		PlayerDetected(MainCharacter);
	}
}

void AEnemy::OnActionRadiusOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		if (AMainCharacter* Character = Cast<AMainCharacter>(OtherActor))
		{
			ClearPatrolTimer();
			StartAttackTimer();
		}
		else if (APatrolPoint* PatrolPoint = Cast<APatrolPoint>(OtherActor))
		{
			ClearPatrolTimer();
			PatrolTarget = Cast<APatrolPoint>(OtherActor)->NextPatrolPoint;
			CheckPatrolTarget();
		}
	}
}

void AEnemy::OnActionRadiusEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int OtherBodyIndex)
{
	if (OtherActor && OtherActor != this)
	{
		if (AMainCharacter* MainCharacter = Cast<AMainCharacter>(OtherActor))
		{
			if (CombatTarget)
			{
				ClearPatrolTimer();
				if (EnemyState != EEnemyState::EES_Attacking)
				{
					Attack();
				}
				StartAttackTimer();
			}
			else if (APatrolPoint* PatrolPoint = Cast<APatrolPoint>(OtherActor))
			{
				if (!CombatTarget)
				{
					ClearPatrolTimer();
					PatrolTarget = Cast<APatrolPoint>(OtherActor)->NextPatrolPoint;
					CheckPatrolTarget();
				}
			}
		}
	}
}

void AEnemy::EnableDebugView(bool IsEnabled) const
{
	if (IsEnabled)
	{
		DrawDebugCone(GetWorld(), GetActorLocation(), GetActorForwardVector(), SightRadius,
			FMath::DegreesToRadians(PeripheralVisionAngle / 2),
			FMath::DegreesToRadians(PeripheralVisionAngle / 2), 12, FColor::Yellow);
	}
}

void AEnemy::Attack()
{
	PlayAttackMontage();
}

void AEnemy::AttackEnd()
{
	EnemyState = EEnemyState::EES_NoState;
}

void AEnemy::StartAttackTimer()
{
	EnemyState = EEnemyState::EES_Attacking;
	GetWorldTimerManager().SetTimer(AttackTimer, this, &AEnemy::Attack, 1.50f, true);
}

void AEnemy::ClearAttackTimer()
{
	GetWorldTimerManager().ClearTimer(AttackTimer);
}

FVector AEnemy::GetTranslationWarpTarget()
{
	if (CombatTarget == nullptr) { return FVector(); }
	const FVector CombatTargetLocation = CombatTarget->GetActorLocation();
	const FVector Location = GetActorLocation();
	FVector TargetDirection = (Location - CombatTargetLocation).GetSafeNormal();
	TargetDirection *= WarpTargetDistance;
	return CombatTargetLocation + TargetDirection;
}

FVector AEnemy::GetRotationWarpTarget()
{
	if (CombatTarget)
	{
		return CombatTarget->GetActorLocation();
	}
	return FVector();
}

void AEnemy::InitializeEnemy()
{
	EnemyController = Cast<AAIController>(GetController());
	if (PawnSensing)
	{
		PawnSensing->OnSeePawn.AddDynamic(this, &ThisClass::PawnSeen);
	}
	ActionRadius->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnActionRadiusOverlap);
	ActionRadius->OnComponentEndOverlap.AddDynamic(this, &ThisClass::OnActionRadiusEndOverlap);
	SpawnDefaultWeapon();
}

void AEnemy::MoveToTarget(const AActor* Target) const
{
	if (EnemyController == nullptr || Target == nullptr) { return; }
	FAIMoveRequest MoveRequest;
	MoveRequest.SetGoalActor(Target);
	MoveRequest.SetAcceptanceRadius(AcceptanceRadius);
	EnemyController->MoveTo(MoveRequest);
}

void AEnemy::CheckPatrolTarget()
{
	if (PatrolTarget)
	{
		GetWorldTimerManager().SetTimer(PatrolTimer, this, &ThisClass::PatrolTimerFinished, 2.0f);
	}
}

void AEnemy::PatrolTimerFinished() const
{
	MoveToTarget(PatrolTarget);
}

void AEnemy::ClearPatrolTimer()
{
	GetWorldTimerManager().ClearTimer(PatrolTimer);
}

void AEnemy::SpawnDefaultWeapon()
{
	if (UWorld* World = GetWorld(); World && WeaponClass)
	{
		AItem* DefaultWeapon = World->SpawnActor<AItem>(WeaponClass);
		DefaultWeapon->Equipped(GetMesh(), FName("RightHandSocket"), this);
		EquippedWeapon = DefaultWeapon;
	}
}

void AEnemy::GetHit_Implementation(ABaseCharacter* Hitter, const FVector& ImpactPoint)
{
	Super::GetHit_Implementation(Hitter, ImpactPoint);
	if (AMainCharacter* MainCharacter = Cast<AMainCharacter>(Hitter))
	{
		ClearAttackTimer();
		PlayerDetected(MainCharacter);
		StartAttackTimer();
	}
}