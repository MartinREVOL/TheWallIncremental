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

		// Attraction vers le centre (déplacement discret par pas = PullStrength * tick logique)
		const FVector ToCenter = Center - E.GetActorLocation();
		const float Dist = ToCenter.Size();
		if (Dist <= KINDA_SMALL_NUMBER) return;

		const FVector Dir = ToCenter / Dist;
		const float Step = PullStrength * LogicTickInterval;

		FHitResult Hit;
		E.SetActorLocation(E.GetActorLocation() + Dir * Step, true, &Hit, ETeleportType::None);
	});
}
