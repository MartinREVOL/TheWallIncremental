#pragma once

#include "CoreMinimal.h"
#include "Ability/TWIAbility.h"
#include "TWIMagicMissileAbility.generated.h"

/**
 * Represents a magic missile ability in the game, derived from ATWIAbility and designed for dealing minor rapid damage to enemies within a small area.
 *
 * This class implements specific logic for the magic missile ability, including activation behavior and periodic ability logic updates. It operates using a recommended radius multiplier for defining the area of effect, and processes enemies within the area to apply damage during each logic tick.
 */
UCLASS()
class ATWIMagicMissileAbility : public ATWIAbility
{
	GENERATED_BODY()

protected:
	// ====== Functions ======
	virtual void OnLogicAbilityTick() override;
};
