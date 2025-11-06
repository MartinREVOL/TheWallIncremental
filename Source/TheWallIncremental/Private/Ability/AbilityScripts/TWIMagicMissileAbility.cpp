#include "Ability/AbilityScripts/TWIMagicMissileAbility.h"

#include "Characters/TWIEnemy.h"

void ATWIMagicMissileAbility::OnLogicAbilityTick()
{
	// Deal damage for each enemy in the area
	ForEachEnemyInArea([this](ATWIEnemy& E)
	{
		DealDamage(&E, DamagePerTick);
	});
}
