#include "Ability/AbilityScripts/TWIExplosiveWaveAbility.h"

#include "Characters/TWIEnemy.h"
#include "Components/SphereComponent.h"

void ATWIExplosiveWaveAbility::OnLogicAbilityTick()
{
	// Deal damage for each enemy in the area
	ForEachEnemyInArea([this](ATWIEnemy& E)
	{
		DealDamage(&E, DamagePerTick);
	});
}
