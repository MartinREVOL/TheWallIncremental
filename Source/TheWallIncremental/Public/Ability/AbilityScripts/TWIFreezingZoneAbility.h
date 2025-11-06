#pragma once

#include "CoreMinimal.h"
#include "Ability/TWIAbility.h"
#include "TWIFreezingZoneAbility.generated.h"

/**
 * A specialized ability that applies a slowing effect to enemies within its area of effect.
 *
 * This class represents a freezing zone ability derived from the ATWIAbility base class.
 * It slows down enemy movement and custom time dilation by a specified amount, periodically
 * refreshing the effect and cleaning up expired slow effects.
 */
UCLASS()
class ATWIFreezingZoneAbility : public ATWIAbility
{
	GENERATED_BODY()

private:
	// ====== Variables ======
	TMap<TWeakObjectPtr<AActor>, float> SlowExpiryByEnemy;

	// ====== Functions ======
	void ApplyOrRefreshSlow(AActor* EnemyActor, float Now);
	void CleanupExpiredSlows(float Now);
	void ClearAllSlows();

protected:
	// ====== Functions ======
	virtual void OnLogicAbilityTick() override;
	virtual void OnEnd() override;

public:
	// ====== Variables ======
	UPROPERTY(EditDefaultsOnly, Category="Freeze")
	float SlowDilation = 0.2f; // 0.2 meaning 20% of the enemy's speed

	// Combien de temps on "rafraîchit" le slow à chaque tick logique.
	UPROPERTY(EditDefaultsOnly, Category="Freeze")
	float SlowRefreshDuration = 1.0f;
};
