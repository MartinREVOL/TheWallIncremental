#include "Ability/AbilityScripts/TWICycloneAbility.h"
#include "Characters/TWIEnemy.h"

void ATWICycloneAbility::OnActivate()
{
	RadiusMultiplier = RadiusScale;
}


void ATWICycloneAbility::OnLogicAbilityTick()
{
	const FVector Center = GetActorLocation();

	ForEachEnemyInArea([&](ATWIEnemy& E)
	{
		DealDamage(&E, DamagePerTick);
		
		const FVector ToCenter3D = Center - E.GetActorLocation();
		FVector ToCenter = ToCenter3D; 
		ToCenter.Z = 1.0f;
		const float Dist = ToCenter.Size();
		if (Dist <= KINDA_SMALL_NUMBER) return;

		const FVector Dir = ToCenter / Dist;

		E.AddExternalForce(Dir * PullStrength, LogicTickInterval);
	});
}
