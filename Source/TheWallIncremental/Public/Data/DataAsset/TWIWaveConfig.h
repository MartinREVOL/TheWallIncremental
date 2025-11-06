#pragma once

#include "CoreMinimal.h"
#include "Characters/TWIEnemy.h"
#include "Engine/DataAsset.h"
#include "TWIWaveConfig.generated.h"

/**
 * This class defines the parameters used to control the behavior of enemy waves, including gold rewards,
 * scaling of enemy health and spawn rates, and spawning configurations like the number of enemies per wave,
 * spawn intervals, and wave durations. It is designed to be editable in the Unreal Engine editor and used dynamically
 * within the wave subsystem of the game.
 *
 * The wave subsystem uses the configurations provided by this class to dynamically control
 * game difficulty and wave progression.
 */
UCLASS()
class THEWALLINCREMENTAL_API UTWIWaveConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	// ====== Variables ======
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Wave|Gold", meta=(ToolTip="Minimum value of gold you get when an enemy is killed. Wil be rando between Min and Max Value."))
	int MinGoldWhenEnemyKilled = 1;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Wave|Gold", meta=(ToolTip="Maximum value of gold you get when an enemy is killed. Wil be rando between Min and Max Value."))
	int MaxGoldWhenEnemyKilled = 10;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Wave|Enemy", meta=(ClampMin="0.0", ClampMax="1.0", UIMin="0.0", UIMax="1.0",
																			ToolTip="Percentage of HP gained per wave (0.1 = 10% gained each wave)."))
	float EnemyHPScaling = 0.1f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Wave|Enemy", meta=(ClampMin="0.0", ClampMax="1.0", UIMin="0.0", UIMax="1.0",
																			ToolTip="Percentage of time between each enemy spawn (0.1 = 10% less each wave)."))
	float EnemiesSpawnRateScaling = 0.1f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Wave|Enemy", meta=(ClampMin="0.0", ClampMax="100.0", UIMin="0.0", UIMax="100.0",
																			ToolTip="Time in seconds between each attack of an enemy. Attack, wait X seconds, then attack again and repeat."))
	float TimeBetweenEnemyDamage = 3.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Wave|Spawning", meta=(ClampMin="0.0"))
	int EnemiesPerWave = 50;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Wave|Spawning")
	TSubclassOf<ATWIEnemy> EnemyClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Wave|Spawning")
	float TimeBetweenEnemiesSpawn = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Wave|Spawning", meta=(ClampMin="0.01", ToolTip="Minimum possible spawn interval between enemies"))
	float MinSpawnIntervalBetweenEnemies = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Wave|Spawning")
	float TimeBetweenWaves = 30.0f;
};
