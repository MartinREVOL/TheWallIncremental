#pragma once

#include "CoreMinimal.h"
#include "Ability/TWIAbility.h"
#include "TWIPoisonBombAbility.generated.h"

/**
 * A subclass of ATWIAbility that implements a poison bomb mechanism for damaging enemies in a defined area over time.
 *
 * This ability inflicts damage to all enemies within its area of effect by ticking damage periodically
 * through the `OnLogicAbilityTick` function.
 */
UCLASS()
class ATWIPoisonBombAbility : public ATWIAbility
{
	GENERATED_BODY()

protected:
	// ====== Functions ======
	virtual void OnLogicAbilityTick() override;
};
