#pragma once

#include "CoreMinimal.h"
#include "Ability/TWIAbility.h"
#include "TWICycloneAbility.generated.h"

/**
 * Special ability that pulls enemies towards the center of its activation area and applies damage to them over time.
 *
 * Inherits from the ATWIAbility base class and overrides specific behavior to implement a cyclone ability.
 */
UCLASS()
class ATWICycloneAbility : public ATWIAbility
{
	GENERATED_BODY()

protected:
	// ====== Functions ======
	virtual void OnLogicAbilityTick() override;

public:
	// ====== Variables ======
	UPROPERTY(EditDefaultsOnly, Category="Cyclone")
	float PullStrength = 200.f;
};
