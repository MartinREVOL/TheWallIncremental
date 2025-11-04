// ... includes existants
#include "Components/SphereComponent.h"
#include "Ability/TWIAbility.generated.h"

UCLASS()
class ATWIAbility : public AActor
{
	GENERATED_BODY()

public:
	ATWIAbility();

	// Déjà existant
	void InitializeAbility(const FVector& InTarget, float InLifetime, float InRadius, float InDamagePerTick);
	void ActivateAbility();
	void DestroyAbility();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	// Hooks pour les classes filles
	virtual void OnActivate() {}
	virtual void OnEnd() {}
	virtual void OnLogicAbilityTick() {}                // discret, basé sur LogicTickInterval
	virtual void OnVFXTickAbility(float Delta) {}   // chaque frame

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USphereComponent* Sphere = nullptr;

	// Paramètres déjà présents dans ta base
	UPROPERTY(EditDefaultsOnly, Category="Ability|Area")
	bool bUseArea = true;

	UPROPERTY(EditDefaultsOnly, Category="Ability|Area")
	float RadiusMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Ability|Tick")
	float LogicTickInterval = 0.2f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ability|Runtime")
	float LogicTickAccumulator = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ability|Runtime")
	FVector Target = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ability|Runtime")
	float Lifetime = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ability|Runtime")
	float Radius = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Ability|Runtime")
	float DamagePerTick = 0.f;

	// === Ajouts pour overlaps ===
	UFUNCTION()
	void HandleBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	                        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	                        bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void HandleEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	                      UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	// Acteurs actuellement dans la zone
	TSet<TWeakObjectPtr<AActor>> OverlappedActors;

	// Helpers (utiles dans les classes filles)
	void ForEachEnemyInArea(TFunctionRef<void(class ATWIEnemy&)> Fn);
	void DealDamage(AActor* TargetActor, float Amount);
};
