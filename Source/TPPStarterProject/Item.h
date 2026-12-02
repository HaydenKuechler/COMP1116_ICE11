#pragma once

#include "CoreMinimal.h"
#include "InteractableInterface.h"
#include "ItemState.h"
#include "GameFramework/Actor.h"
#include "Item.generated.h"

// Forward Declarations
class USceneComponent;
class USphereComponent;
class USkeletalMeshComponent;
class AMainCharacter;

UCLASS()
class TPPSTARTERPROJECT_API AItem : public AActor, public IInteractableInterface
{
	GENERATED_BODY()
	
public:	
	AItem();
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Interaction)
	bool bInteractorIsWithinRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Interaction)
	TObjectPtr<AMainCharacter> Character;


	// Components
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Components)
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Components)
	TObjectPtr<USphereComponent> InteractRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Components)
	TObjectPtr<USkeletalMeshComponent> ItemMesh;

	// Item State
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Interaction)
	EItemState ItemState = EItemState::EIS_Hovering;

	// Interaction Functions
	void AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName) const;

protected:
	virtual void BeginPlay() override;

	// Overlap Functions
	UFUNCTION(BlueprintCallable)
	virtual void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(BlueprintCallable)
	virtual void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION(BlueprintCallable, Category = Interaction)
	void EquipItem(AMainCharacter* CharacterInstigator);
};
