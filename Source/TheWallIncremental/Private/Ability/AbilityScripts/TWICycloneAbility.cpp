#include "Ability/AbilityScripts/TWICycloneAbility.h"

#include "Characters/TWIEnemy.h"

void ATWICycloneAbility::OnLogicAbilityTick()
{
	FVector Center = GetActorLocation();

	// Iterate over each enemy within the area of effect
	// Apply damage to each enemy, and pull them toward the center of the cyclone
	ForEachEnemyInArea([&](ATWIEnemy& E)
	{
		DealDamage(&E, DamagePerTick);

		// One problem with this approach is that all enemies gather at the same point overlapping each other
		// By lack of time we did not correct this
		FVector CenterXY = FVector(Center.X, Center.Y, E.GetActorLocation().Z);
		FVector ToCenter = CenterXY - E.GetActorLocation();
		const float Dist = ToCenter.Size();
		if (Dist <= KINDA_SMALL_NUMBER) return;

		const FVector Dir = ToCenter / Dist;

		// Apply an external pulling force to the enemy, proportional to the configured pull strength.
		E.AddExternalForce(Dir * PullStrength);
	});
}
