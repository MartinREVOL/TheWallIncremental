#pragma once

#include "CoreMinimal.h"
#include "Ability/TWIAbility.h"
#include "TWICycloneAbility.generated.h"

// Aspire vers le centre + DoT. Taille de zone plus grande par défaut.
UCLASS()
class ATWICycloneAbility : public ATWIAbility
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="Cyclone")
	float PullStrength = 1200.f; // uu/s

	UPROPERTY(EditDefaultsOnly, Category="Cyclone")
	float RadiusScale = 1.5f;

protected:
	virtual void OnActivate() override;
	virtual void OnLogicAbilityTick() override;
};
