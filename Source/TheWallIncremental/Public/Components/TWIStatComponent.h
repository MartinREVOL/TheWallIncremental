#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/Types.h"
#include "TWIStatComponent.generated.h"

/**
 * UTWIStatComponent is a customizable component that allows actors to manage a collection of statistical data
 * (e.g., health, speed, etc.) represented by key-value pairs, where the key is an enumeration of type EStat.
 * This component exposes several methods for modifying, querying, and initializing these stats.
 * It is designed to be used in conjunction with Blueprints and integrates seamlessly into the Unreal Engine ecosystem.
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class THEWALLINCREMENTAL_API UTWIStatComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	// ====== Variables ======
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Stats")
	TMap<EStat, float> Stats;

public:
	UTWIStatComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// ====== Functions ======
	UFUNCTION(BlueprintCallable, Category = "Stats")
	float GetStat(EStat Stat) const;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	bool HasStat(EStat Stat) const;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void AddToStat(EStat Stat, float Delta);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void SetStat(EStat Stat, float Value);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void InitializeStat(EStat Stat, float Value);
};