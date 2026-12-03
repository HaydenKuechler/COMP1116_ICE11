#pragma once

#include "CoreMinimal.h"
#include "BaseCharacter.h"
#include "ActionState.h"
#include "CharacterState.h"
#include "GameFramework/Character.h"
#include "MainCharacter.generated.h"

// Forward Declarations
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;
class UCameraComponent;
class USpringArmComponent;
class UAnimMontage;
class AItem;

UCLASS()
class TPPSTARTERPROJECT_API AMainCharacter : public ABaseCharacter
{
	GENERATED_BODY()

public:
	
	AMainCharacter();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void Jump() override;
	virtual void StopJumping() override;

	// Interaction Properties
	UPROPERTY(VisibleAnywhere, Category = Interaction)
	TObjectPtr<AActor> InteractableActor;

	// States
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"), Category = States)
	ECharacterState CharacterState = ECharacterState::ECS_Unequipped;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"), Category = States)
	EActionState ActionState = EActionState::EAS_Unoccupied;

	virtual void GetHit_Implementation(ABaseCharacter* Hitter, const FVector& ImpactPoint) override;

protected:
	
	virtual void BeginPlay() override;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TObjectPtr<UInputMappingContext> TPPContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TObjectPtr<UInputAction> AttackAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TObjectPtr<UInputAction> DodgeAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TObjectPtr<UInputAction> RunAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	TObjectPtr<UInputAction> QuitAction;

	UFUNCTION(BlueprintCallable, Category = Input)
	void Move(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = Input)
	void Look(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = Input)
	void Interact(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = Input)
	void Attack(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = Input)
	void Dodge(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = Input)
	void Run(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = Input)
	void StopRunning(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = Input)
	void Quit(const FInputActionValue& Value);

	UFUNCTION(BlueprintCallable, Category = Interaction)

	void DodgeEnd();

	// Interaction Functions
	UFUNCTION(BlueprintCallable, Category = Interaction)
	void AttackEnd();

	UFUNCTION(BlueprintCallable, Category = Interaction)
	void AttachWeaponToBack();

	UFUNCTION(BlueprintCallable, Category = Interaction)
	void AttachWeaponToHand();

	UFUNCTION(BlueprintCallable, Category = Interaction)
	void FinishEquipping();

	UFUNCTION(BlueprintCallable)
	void HitReactEnd();

	// local functions
	bool CanAttack() const;
	bool CanDisarm() const;
	bool CanArm() const;
	void Disarm();
	void Arm();

private:

	void PlayEquipMontage(const FName& SectionName) const;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"), Category = Properties)
	TObjectPtr<UCameraComponent> ViewCamera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"), Category = Properties)
	TObjectPtr<USpringArmComponent> CameraBoom;

	// Animation Montages
	UPROPERTY(EditAnywhere, Category = Combat)
	TObjectPtr<UAnimMontage> EquipMontage;

	void PerformSphereTrace();

	UPROPERTY(EditDefaultsOnly, Category = Combat)
	TObjectPtr<UAnimMontage> DodgeMontage;

	void PlayDodgeMontage();


};
