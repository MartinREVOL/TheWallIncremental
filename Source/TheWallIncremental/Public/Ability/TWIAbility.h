#pragma once

#include "Components/SphereComponent.h"
#include "TWIAbility.generated.h"

/**
 * Base class for an ability in the game, derived from AActor.
 * This class provides functionality for activating abilities, managing their lifetime and area, and inflicting damage on overlapping actors.
 */
UCLASS()
class ATWIAbility : public AActor
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;

	// ====== Variables ======
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USphereComponent* Sphere = nullptr;

	UPROPERTY(EditDefaultsOnly, Category="Ability")
	bool bUseArea = true;
	
	FVector Target = FVector::ZeroVector;
	float Lifetime = 0.f;
	float Radius = 0.f;
	float DamagePerTick = 0.f;
	TSet<TWeakObjectPtr<AActor>> OverlappedActors;

	// ====== Functions ======
	UFUNCTION()
	void HandleBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void HandleEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	virtual void OnActivate() {}
	virtual void OnEnd() {}
	virtual void OnLogicAbilityTick() {}
	virtual void OnVFXTickAbility(float Delta) {}
	void ForEachEnemyInArea(TFunctionRef<void(class ATWIEnemy&)> Fn);
	void DealDamage(AActor* TargetActor, float Amount);
	void DestroyAbility();
	
public:
	ATWIAbility();
	virtual void Tick(float DeltaSeconds) override;

	// ====== Functions ======
	void InitializeAbility(const FVector& InTarget, float InLifetime, float InRadius, float InDamagePerTick, const TSubclassOf<ATWIAbility> AbilityClass);
	void ActivateAbility();
};
