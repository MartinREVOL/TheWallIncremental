#include "Ability/AbilityScripts/TWIPoisonBombAbility.h"
#include "Characters/TWIEnemy.h"

void ATWIPoisonBombAbility::OnLogicAbilityTick()
{
	ForEachEnemyInArea([this](ATWIEnemy& E)
	{
		DealDamage(&E, DamagePerTick);
	});
}
