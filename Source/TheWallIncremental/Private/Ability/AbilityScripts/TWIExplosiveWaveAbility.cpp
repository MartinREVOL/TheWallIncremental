#include "Ability/AbilityScripts/TWIExplosiveWaveAbility.h"

#include "Characters/TWIEnemy.h"
#include "Components/SphereComponent.h"

void ATWIExplosiveWaveAbility::OnActivate()
{
	// If the sphere component exists, find all overlapping actors within the explosion's area.
	if (Sphere)
	{
		TArray<AActor*> Hits;
		Sphere->GetOverlappingActors(Hits, ATWIEnemy::StaticClass());
		for (AActor* A : Hits)
			DealDamage(A, 1e9f); // Extremely high damage value ensures instant death.
	}

	// Instant effect ability -> destroy itself immediately after activation.
	DestroyAbility();
}
