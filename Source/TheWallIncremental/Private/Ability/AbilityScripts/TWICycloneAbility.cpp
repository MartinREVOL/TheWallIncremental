#include "Ability/AbilityScripts/TWICycloneAbility.h"
#include "Characters/TWIEnemy.h"

void ATWICycloneAbility::OnActivate()
{
}


void ATWICycloneAbility::OnLogicAbilityTick()
{
	FVector Center = GetActorLocation();

	ForEachEnemyInArea([&](ATWIEnemy& E)
	{
		DealDamage(&E, DamagePerTick);
		
		FVector CenterXY = FVector(Center.X, Center.Y, E.GetActorLocation().Z);
		FVector ToCenter = CenterXY - E.GetActorLocation();
		const float Dist = ToCenter.Size();
		if (Dist <= KINDA_SMALL_NUMBER) return;

		const FVector Dir = ToCenter / Dist;

		E.AddExternalForce(Dir * PullStrength);
	});
}
