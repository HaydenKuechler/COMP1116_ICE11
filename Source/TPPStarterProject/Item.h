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
class UBoxComponent;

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

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Components)
	TObjectPtr<UBoxComponent> WeaponBox;

	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<USceneComponent> BoxTraceStart;

	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<USceneComponent> BoxTraceEnd;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Properties")
	FVector BoxTraceExtent = FVector(5.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Properties")
	bool bShowBoxDebug = false;

	// Item State
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Interaction)
	EItemState ItemState = EItemState::EIS_Hovering;

	// Interaction Functions
	void AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName) const;

	UFUNCTION(BlueprintCallable)
	void Equipped(USceneComponent* InParent, FName InSocketName, ABaseCharacter* CharacterInstigator);

	UFUNCTION(BlueprintCallable)
	void PlayEquipSound() const;

	UFUNCTION(BlueprintCallable)
	void PlayAttackSound() const;

	UFUNCTION(BlueprintCallable)
	void PlayHitSound() const;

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

	UFUNCTION(BlueprintCallable)
	virtual void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UPROPERTY(EditAnywhere, Category = "Item Properties")
	float Damage = 20.f;

	bool ActorIsSameType(const AActor* OtherActor) const;
	UPROPERTY(EditAnywhere, Category = Sound)
	TObjectPtr<USoundBase> EquipSound;

	UPROPERTY(EditAnywhere, Category = Sound)
	TObjectPtr<USoundBase> AttackSound;

	UPROPERTY(EditAnywhere, Category = Sound)
	TObjectPtr<USoundBase> HitSound;
	void BoxTrace(FHitResult& BoxHit);

	void ExecuteGetHit(const FHitResult& BoxHit);
};
