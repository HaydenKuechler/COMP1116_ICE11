#include "Item.h"

#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/BoxComponent.h"
#include "MainCharacter.h"
#include <Kismet/GameplayStatics.h>

AItem::AItem()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
	SetRootComponent(SceneRoot);

	InteractRadius = CreateDefaultSubobject<USphereComponent>(TEXT("InteractRadius"));
	InteractRadius->SetupAttachment(GetRootComponent());

	ItemMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("ItemMesh"));
	ItemMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	ItemMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Block);
	ItemMesh->SetCollisionEnabled(ECollisionEnabled::Type::QueryOnly);
	ItemMesh->SetupAttachment(GetRootComponent());


	WeaponBox = CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponBox"));
	WeaponBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WeaponBox->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
	WeaponBox->SetWorldLocation(FVector(0.0f, 0.0f, -70.0f));
	WeaponBox->SetBoxExtent(FVector(3.0f, 1.0f, 50.0f));
	WeaponBox->SetupAttachment(ItemMesh);
	BoxTraceStart = CreateDefaultSubobject<USceneComponent>(TEXT("Box Trace Start"));
	BoxTraceStart->SetupAttachment(ItemMesh);
	BoxTraceEnd = CreateDefaultSubobject<USceneComponent>(TEXT("Box Trace End"));
	BoxTraceEnd->SetupAttachment(ItemMesh);

}

void AItem::AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName) const
{
	FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
	ItemMesh->AttachToComponent(InParent, TransformRules, InSocketName);
}

void AItem::BeginPlay()
{
	Super::BeginPlay();
	
	// bind the overlap events
	if (InteractRadius)
	{
		InteractRadius->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnSphereOverlap);
		InteractRadius->OnComponentEndOverlap.AddDynamic(this, &ThisClass::OnSphereEndOverlap);
	}

	WeaponBox->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnBoxOverlap);
}

void AItem::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor != this)
	{
		Character = Cast<AMainCharacter>(OtherActor);
		if (Character)
		{
			bInteractorIsWithinRadius = true;
		}
	}
}

void AItem::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor != this)
	{
		Character = nullptr;
		bInteractorIsWithinRadius = false;
		ItemMesh->SetRenderCustomDepth(false);
	}
}

void AItem::EquipItem(AMainCharacter* CharacterInstigator)
{
	if (CharacterInstigator)
	{
		FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
		ItemState = EItemState::EIS_Equipped;
		CharacterInstigator->EquippedWeapon = this;
		CharacterInstigator->ActionState = EActionState::EAS_Unoccupied;
		CharacterInstigator->CharacterState = ECharacterState::ECS_EquippedOneHandedWeapon;
		ItemMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
		ItemMesh->AttachToComponent(CharacterInstigator->GetMesh(), TransformRules, TEXT("RightHandSocket"));
		InteractRadius->DestroyComponent();
	}
}

void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (Character && !Character->InteractableActor)
	{
		ItemMesh->SetRenderCustomDepth(false);
	}

}

void AItem::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	auto BaseCharacter = Cast<ABaseCharacter>(OtherActor);
	if (OtherActor != this && BaseCharacter && BaseCharacter->EquippedWeapon != this)
	{
		if (ActorIsSameType(OtherActor) || OtherActor->ActorHasTag(FName("Dodging"))) { return; }
		FHitResult BoxHit;
		BoxTrace(BoxHit);
		ExecuteGetHit(BoxHit);
		UGameplayStatics::ApplyDamage(OtherActor, Damage, nullptr, this, nullptr);
		PlayHitSound();
	}
}

bool AItem::ActorIsSameType(const AActor* OtherActor) const
{
	return GetOwner()->ActorHasTag(TEXT("Enemy")) && OtherActor->ActorHasTag(TEXT("Enemy"));
}

void AItem::PlayEquipSound() const
{
	if (EquipSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, EquipSound, GetActorLocation());
	}
}
void AItem::PlayAttackSound() const
{
	if (AttackSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, AttackSound, GetActorLocation());
	}
}
void AItem::PlayHitSound() const
{
	if (HitSound)
	{
		UGameplayStatics::PlaySound2D(GetWorld(), HitSound);
	}
}

void AItem::BoxTrace(FHitResult& BoxHit)
{
	const FVector Start = BoxTraceStart->GetComponentLocation();
	const FVector End = BoxTraceEnd->GetComponentLocation();
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);
	ActorsToIgnore.Add(GetOwner());
	UKismetSystemLibrary::BoxTraceSingle(
		this,
		Start, End,
		BoxTraceExtent, BoxTraceStart->GetComponentRotation(),
		ETraceTypeQuery::TraceTypeQuery1,
		true,
		ActorsToIgnore,
		bShowBoxDebug ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None,
		BoxHit,
		true);
}

void AItem::Equipped(USceneComponent* InParent, FName InSocketName, ABaseCharacter* CharacterInstigator)
{
	if (CharacterInstigator)
	{
		SetOwner(CharacterInstigator);
		ItemState = EItemState::EIS_Equipped;
		CharacterInstigator->EquippedWeapon = this;
		ItemMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
		ItemMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		AttachMeshToSocket(InParent, InSocketName);
		InteractRadius->DestroyComponent();
		PlayEquipSound();
		if (AMainCharacter* MainCharacter = Cast<AMainCharacter>(CharacterInstigator))
		{
			MainCharacter->ActionState = EActionState::EAS_Unoccupied;
			MainCharacter->CharacterState = ECharacterState::ECS_EquippedOneHandedWeapon;
		}
	}
}

void AItem::ExecuteGetHit(const FHitResult& BoxHit)
{
	ABaseCharacter* BaseCharacter = Cast<ABaseCharacter>(BoxHit.GetActor());
	ABaseCharacter* OwnerCharacter = Cast<ABaseCharacter>(GetOwner());
	if (BaseCharacter && OwnerCharacter)
	{
		if (const IHitInterface* HitInterface = Cast<IHitInterface>(BaseCharacter))
		{
			HitInterface->Execute_GetHit(BoxHit.GetActor(), OwnerCharacter, BoxHit.ImpactPoint);
		}
	}
}
