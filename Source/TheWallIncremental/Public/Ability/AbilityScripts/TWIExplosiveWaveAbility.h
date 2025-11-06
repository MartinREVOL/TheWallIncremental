#pragma once

#include "CoreMinimal.h"
#include "Ability/TWIAbility.h"
#include "TWIExplosiveWaveAbility.generated.h"

/**
 * Special ability that destroy all enemies in a radius.
 *
 * Inherits from the ATWIAbility base class and overrides specific behavior.
 */
UCLASS()
class ATWIExplosiveWaveAbility : public ATWIAbility
{
	GENERATED_BODY()

protected:
	// ====== Functions ======
	virtual void OnLogicAbilityTick() override;
};
