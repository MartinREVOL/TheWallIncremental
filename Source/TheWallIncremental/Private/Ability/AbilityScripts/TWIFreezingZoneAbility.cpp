#include "Ability/AbilityScripts/TWIFreezingZoneAbility.h"

#include "Characters/TWIEnemy.h"
#include "Engine/World.h"

void ATWIFreezingZoneAbility::OnLogicAbilityTick()
{
	const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;

	// Iterate over all enemies within the area of effect to deal damage and apply slow effect
	ForEachEnemyInArea([&](ATWIEnemy& E)
	{
		DealDamage(&E, DamagePerTick);
		ApplyOrRefreshSlow(&E, Now);
	});

	// Remove slow effects that are no longer valid.
	CleanupExpiredSlows(Now);
}

void ATWIFreezingZoneAbility::OnEnd()
{
	// Ensure no slowed actors remain after the ability ends.
	ClearAllSlows();
}

void ATWIFreezingZoneAbility::ApplyOrRefreshSlow(AActor* EnemyActor, float Now)
{
	if (!EnemyActor) return;
	
	// If the actor is not already slowed, apply the slow effect by adjusting its time dilation.
	if (!SlowExpiryByEnemy.Contains(EnemyActor))
		EnemyActor->CustomTimeDilation = FMath::Clamp(SlowDilation, 0.05f, 1.0f);

	// Update or add the slow expiry time for the actor.
	SlowExpiryByEnemy.FindOrAdd(EnemyActor) = Now + SlowRefreshDuration;
}

void ATWIFreezingZoneAbility::CleanupExpiredSlows(float Now)
{
	TArray<TWeakObjectPtr<AActor>> ToRestore;

	// Find actors with expired slow effects or invalid references.
	for (auto& Pair : SlowExpiryByEnemy)
	{
		if (!Pair.Key.IsValid() || Pair.Value <= Now)
			ToRestore.Add(Pair.Key);
	}

	// Restore normal behavior and remove expired entries from the map.
	for (const TWeakObjectPtr<AActor>& WeakA : ToRestore)
	{
		if (AActor* A = WeakA.Get())
			A->CustomTimeDilation = 1.0f;
		
		SlowExpiryByEnemy.Remove(WeakA);
	}
}

void ATWIFreezingZoneAbility::ClearAllSlows()
{
	// Iterate through all currently slowed actors and restore default time dilation
	for (auto& Pair : SlowExpiryByEnemy)
	{
		if (Pair.Key.IsValid())
			Pair.Key->CustomTimeDilation = 1.0f;
	}
	
	SlowExpiryByEnemy.Empty();
}
