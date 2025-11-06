#include "Ability/AbilityScripts/TWIMagicMissileAbility.h"
#include "Characters/TWIEnemy.h"

void ATWIMagicMissileAbility::OnActivate()
{
	// RadiusMultiplier = RecommendedRadiusMultiplier;
}

void ATWIMagicMissileAbility::OnLogicAbilityTick()
{
	ForEachEnemyInArea([this](ATWIEnemy& E)
	{
		DealDamage(&E, DamagePerTick);
	});
}
