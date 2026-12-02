#include "Item.h"

#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "MainCharacter.h"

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

