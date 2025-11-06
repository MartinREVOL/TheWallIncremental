#pragma once

#include "CoreMinimal.h"
#include "Ability/TWIAbility.h"
#include "TWIExplosiveWaveAbility.generated.h"

UCLASS()
class ATWIExplosiveWaveAbility : public ATWIAbility
{
	GENERATED_BODY()

public:
	// UPROPERTY(EditDefaultsOnly, Category="ExplosiveWave")
	// float RadiusScaleOnActivate = 0.75f;

protected:
	virtual void OnActivate() override;
};
