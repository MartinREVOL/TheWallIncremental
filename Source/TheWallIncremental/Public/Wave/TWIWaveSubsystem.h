#pragma once

#include "CoreMinimal.h"
#include "TWISpawnZone.h"
#include "Data/DataAsset/TWIWaveConfig.h"
#include "Subsystems/WorldSubsystem.h"
#include "TWIWaveSubsystem.generated.h"

/**
 * This class is implemented as a world subsystem to handle wave logic in the game. It coordinates
 * enemy spawning, wave progression, and interactions with other components such as spawn zones,
 * wave configuration, and the target wall.
 *
 * It provides a range of Blueprint-exposed functions to allow designers to control the wave
 * system and query wave-related data.
 */
UCLASS(Config=Engine)
class THEWALLINCREMENTAL_API UTWIWaveSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

private:
	// ====== Variables ======
	int WaveIndex = 0;
	UTWIWaveConfig* WaveConfig = nullptr;
	TWeakObjectPtr<ATWISpawnZone> SpawnZone = nullptr;
	AActor* TargetWall = nullptr;
	FTimerHandle SpawnTimerHandle;
	FTimerHandle NextWaveHandle;
	int32 SpawnedEnemies = 0;

	UPROPERTY(Config) // This variable is set in the "/Config/DefaultEngine.ini" file to use a Data-Driven method
	TSoftObjectPtr<UTWIWaveConfig> WaveConfigAsset;

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// ====== Functions ======
	UFUNCTION(BlueprintCallable, Category = "Wave")
	void RegisterSpawnZone(ATWISpawnZone* Zone);
	
	UFUNCTION(BlueprintCallable, Category = "Wave")
	void StartNextWave();

	UFUNCTION(BlueprintCallable, Category = "Wave")
	void SpawnEnemyBatch();

	UFUNCTION(BlueprintCallable, Category = "Wave")
	void EndGame();

	UFUNCTION(BlueprintCallable, Category = "Wave")
	float GetEnemyScaledHP(ATWIEnemy* Enemy) const;
	
	UFUNCTION(BlueprintCallable, Category = "Wave")
	float GetScaledSpawnRate() const;
	
	UFUNCTION(BlueprintCallable, Category = "Wave")
	float GetTimeBetweenEnemyDamage() const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Wave")
	int GetWaveIndex() const { return WaveIndex; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Wave")
	float  GetTimeUntilNextWave() const { return GetWorld()->GetTimerManager().GetTimerRemaining(NextWaveHandle); }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Wave")
	float GetWaveDuration() const { return WaveConfig->TimeBetweenWaves; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Wave")
	float GetMinGoldWhenEnemyKilled() const { return WaveConfig->MinGoldWhenEnemyKilled; }

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Wave")
	float GetMaxGoldWhenEnemyKilled() const { return WaveConfig->MaxGoldWhenEnemyKilled; }
};
