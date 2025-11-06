#include "Ability/AbilityScripts/TWIExplosiveWaveAbility.h"
#include "Characters/TWIEnemy.h"
#include "Components/SphereComponent.h"

void ATWIExplosiveWaveAbility::OnActivate()
{
	// RadiusMultiplier = RadiusScaleOnActivate;

	// Touche tout ce qui est déjà dans la zone à l'instant T
	if (Sphere)
	{
		TArray<AActor*> Hits;
		Sphere->GetOverlappingActors(Hits, ATWIEnemy::StaticClass());
		for (AActor* A : Hits)
		{
			DealDamage(A, 1e9f); // "kill" instantané
		}
	}

	// Effet instantané -> on se détruit
	DestroyAbility();
}
