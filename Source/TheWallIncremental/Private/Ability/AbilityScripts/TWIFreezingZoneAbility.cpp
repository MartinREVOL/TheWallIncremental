#include "Ability/AbilityScripts/TWIFreezingZoneAbility.h"
#include "Characters/TWIEnemy.h"
#include "Engine/World.h"

void ATWIFreezingZoneAbility::OnLogicAbilityTick()
{
	const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;

	// DoT + refresh slow pour les ennemis présents
	ForEachEnemyInArea([&](ATWIEnemy& E)
	{
		DealDamage(&E, DamagePerTick);
		ApplyOrRefreshSlow(&E, Now);
	});

	// Nettoyage des slows expirés (ennemis sortis de zone)
	CleanupExpiredSlows(Now);
}

void ATWIFreezingZoneAbility::OnEnd()
{
	ClearAllSlows();
}

void ATWIFreezingZoneAbility::ApplyOrRefreshSlow(AActor* EnemyActor, float Now)
{
	if (!EnemyActor) return;

	// Si on pose le slow pour la 1ère fois, on applique la dilation
	if (!SlowExpiryByEnemy.Contains(EnemyActor))
	{
		EnemyActor->CustomTimeDilation = FMath::Clamp(SlowDilation, 0.05f, 1.0f);
	}

	SlowExpiryByEnemy.FindOrAdd(EnemyActor) = Now + SlowRefreshDuration;
}

void ATWIFreezingZoneAbility::CleanupExpiredSlows(float Now)
{
	TArray<TWeakObjectPtr<AActor>> ToRestore;

	for (auto& Pair : SlowExpiryByEnemy)
	{
		if (!Pair.Key.IsValid() || Pair.Value <= Now)
		{
			ToRestore.Add(Pair.Key);
		}
	}

	for (const TWeakObjectPtr<AActor>& WeakA : ToRestore)
	{
		if (AActor* A = WeakA.Get())
		{
			A->CustomTimeDilation = 1.0f;
		}
		SlowExpiryByEnemy.Remove(WeakA);
	}
}

void ATWIFreezingZoneAbility::ClearAllSlows()
{
	for (auto& Pair : SlowExpiryByEnemy)
	{
		if (Pair.Key.IsValid())
		{
			Pair.Key->CustomTimeDilation = 1.0f;
		}
	}
	SlowExpiryByEnemy.Empty();
}
