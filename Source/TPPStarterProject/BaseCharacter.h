#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HitInterface.h"
#include "BaseCharacter.generated.h"

// Forward Declarations
class UAnimMontage;
class AItem;

UCLASS()
class TPPSTARTERPROJECT_API ABaseCharacter : public ACharacter, public IHitInterface
{
	GENERATED_BODY()

public:
	ABaseCharacter();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Interaction)
	TObjectPtr<AItem> EquippedWeapon;

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController*
		EventInstigator, AActor* DamageCauser) override;

	virtual void GetHit_Implementation(ABaseCharacter* Hitter, const FVector& ImpactPoint) override;

	UFUNCTION(BlueprintCallable)
	void SetWeaponCollisionEnabled(ECollisionEnabled::Type CollisionEnabled) const;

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

	void PlayHitReactMontage(const FName& SectionName) const;
	void DirectionalHitReact(const FVector& ImpactPoint) const;

	UPROPERTY(EditAnywhere, Category = Combat)
	TObjectPtr<UParticleSystem> HitParticles;

	UFUNCTION(BlueprintCallable, Category = Combat)
	void SpawnHitParticles(const FVector& ImpactPoint);
	UPROPERTY(EditDefaultsOnly, Category = Combat)
	TObjectPtr<UAnimMontage> HitReactMontage;
};
