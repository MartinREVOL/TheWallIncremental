#include "Ability/AbilityScripts/TWIPoisonBombAbility.h"

#include "Characters/TWIEnemy.h"

void ATWIPoisonBombAbility::OnLogicAbilityTick()
{
	// Deal damage for each enemy in the area
	ForEachEnemyInArea([this](ATWIEnemy& E)
	{
		DealDamage(&E, DamagePerTick);
	});
}
