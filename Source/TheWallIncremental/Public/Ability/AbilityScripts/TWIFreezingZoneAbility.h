#pragma once

#include "CoreMinimal.h"
#include "Ability/TWIAbility.h"
#include "TWIFreezingZoneAbility.generated.h"

// Zone qui inflige un DoT et ralentit temporairement les ennemis.
// Implémentation générique du slow via CustomTimeDilation (pas besoin d’API côté ennemi).
UCLASS()
class ATWIFreezingZoneAbility : public ATWIAbility
{
	GENERATED_BODY()

public:
	// 0.5 => l’ennemi tournera à 50% de sa vitesse (time dilation = 0.5)
	UPROPERTY(EditDefaultsOnly, Category="Freeze")
	float SlowDilation = 0.2f;

	// Combien de temps on "rafraîchit" le slow à chaque tick logique.
	UPROPERTY(EditDefaultsOnly, Category="Freeze")
	float SlowRefreshDuration = 1.0f;

protected:
	virtual void OnLogicAbilityTick() override;
	virtual void OnEnd() override;

private:
	// On garde la fin de slow par ennemi
	TMap<TWeakObjectPtr<AActor>, float> SlowExpiryByEnemy;

	void ApplyOrRefreshSlow(AActor* EnemyActor, float Now);
	void CleanupExpiredSlows(float Now);
	void ClearAllSlows();
};
