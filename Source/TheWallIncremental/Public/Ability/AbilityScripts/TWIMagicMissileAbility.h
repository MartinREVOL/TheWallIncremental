#pragma once

#include "CoreMinimal.h"
#include "Ability/TWIAbility.h"
#include "TWIMagicMissileAbility.generated.h"

UCLASS()
class ATWIMagicMissileAbility : public ATWIAbility
{
	GENERATED_BODY()

public:
	// // Petits dégâts rapides dans une petite zone
	// UPROPERTY(EditDefaultsOnly, Category="MagicMissile")
	// float RecommendedRadiusMultiplier = 1.0f; // appliqué à l’activation

protected:
	virtual void OnActivate() override;
	virtual void OnLogicAbilityTick() override;
};
