#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BaseCharacter.generated.h"

// Forward Declarations
class UAnimMontage;
class AItem;

UCLASS()
class TPPSTARTERPROJECT_API ABaseCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ABaseCharacter();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Interaction)
	TObjectPtr<AItem> EquippedWeapon;

protected:
	virtual void BeginPlay() override;

	// Animation Montages
	UPROPERTY(EditAnywhere, Category = Combat)
	TObjectPtr<UAnimMontage> AttackMontage;

	// Montage Sections
	UPROPERTY(EditAnywhere, Category = Combat)
	TArray<FName> AttackMontageSections;

	void PlayMontageSection(UAnimMontage* Montage, FName SectionName) const;
	int32 PlayRandomMontageSection(UAnimMontage* Montage, const TArray<FName>& SectionNames) const;

	// Montage Functions
	int32 PlayAttackMontage() const;
};
