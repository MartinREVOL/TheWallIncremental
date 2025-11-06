#pragma once

#include "CoreMinimal.h"
#include "Components/ArrowComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Actor.h"
#include "TWISpawnZone.generated.h"

/**
 * Represents a spawn zone that provides functionality for generating random
 * spawn points within a box-shaped area. This class is intended to be used
 * in game environments where objects or entities need to be spawned.
 */
UCLASS()
class THEWALLINCREMENTAL_API ATWISpawnZone : public AActor
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	// ====== Components ======
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Spawn")
	USceneComponent* Root;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Spawn")
	UBoxComponent* SpawnBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Spawn")
	UArrowComponent* DirectionIndicator;

public:
	ATWISpawnZone();
	virtual void Tick(float DeltaTime) override;

	// ====== Functions ======
	UFUNCTION(BlueprintCallable, Category = "Spawn")
	FVector GetRandomSpawnPoint() const;
};
