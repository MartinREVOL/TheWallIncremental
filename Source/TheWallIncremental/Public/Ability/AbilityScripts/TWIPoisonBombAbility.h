#pragma once

#include "CoreMinimal.h"
#include "Ability/TWIAbility.h"
#include "TWIPoisonBombAbility.generated.h"

// DoT de zone pendant X secondes.
UCLASS()
class ATWIPoisonBombAbility : public ATWIAbility
{
	GENERATED_BODY()

protected:
	virtual void OnLogicAbilityTick() override;
};
