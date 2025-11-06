#pragma once

#include "Components/SphereComponent.h"
#include "TWIAbility.generated.h"

UCLASS()
class ATWIAbility : public AActor
{
	GENERATED_BODY()

public:
	ATWIAbility();

	void InitializeAbility(const FVector& InTarget, float InLifetime, float InRadius, float InDamagePerTick, const TSubclassOf<ATWIAbility> AbilityClass);
	void ActivateAbility();
	void DestroyAbility();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Hooks for child classes
	virtual void OnActivate() {}
	virtual void OnEnd() {}
	virtual void OnLogicAbilityTick() {}
	virtual void OnVFXTickAbility(float Delta) {}

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USphereComponent* Sphere = nullptr;

	// Paramètres déjà présents dans ta base
	UPROPERTY(EditDefaultsOnly, Category="Ability|Area")
	bool bUseArea = true;

	// UPROPERTY(EditDefaultsOnly, Category="Ability|Area")
	// float RadiusMultiplier = 1.f;
	//
	// UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ability|Tick")
	// float LogicTickInterval = 0.2f;
	//
	// UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ability|Runtime")
	// float LogicTickAccumulator = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Ability|Runtime")
	FVector Target = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category="Ability|Runtime")
	float Lifetime = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Ability|Runtime")
	float Radius = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Ability|Runtime")
	float DamagePerTick = 0.f;

	// === Overlaps ===
	UFUNCTION()
	void HandleBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void HandleEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	TSet<TWeakObjectPtr<AActor>> OverlappedActors;

	void ForEachEnemyInArea(TFunctionRef<void(class ATWIEnemy&)> Fn);
	void DealDamage(AActor* TargetActor, float Amount);
};
