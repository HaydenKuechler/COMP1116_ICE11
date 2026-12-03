#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HitInterface.generated.h"

// Forward declaration
class ABaseCharacter;

UINTERFACE(MinimalAPI)
class UHitInterface : public UInterface
{
	GENERATED_BODY()
};
class TPPSTARTERPROJECT_API IHitInterface
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = Combat, meta = (DisplayName = "GetHit"))
	void GetHit(ABaseCharacter* Hitter, const FVector& ImpactPoint);
};