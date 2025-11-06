// Fill out your copyright notice in the Description page of Project Settings.


#include "TheWallIncremental/Public/Wave/TWIWaveSubsystem.h"

#include "Characters/TWIEnemy.h"
#include "Characters/TWIWall.h"
#include "Data/TWILogCategory.h"
#include "Kismet/GameplayStatics.h"

void UTWIWaveSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	if (WaveConfigAsset.IsNull() == false)
	{
		// Load asset
		WaveConfig = WaveConfigAsset.LoadSynchronous();
		if (WaveConfig) UE_LOG(TWIWaveSubsystem, Log, TEXT("Loaded WaveConfig: HPScaling=%.2f, SpawnRateScaling=%.2f"), WaveConfig->EnemyHPScaling, WaveConfig->EnemiesSpawnRateScaling);
	}
	else
	{
		UE_LOG(TWIWaveSubsystem, Warning, TEXT("No WaveConfig asset assigned to WaveSubsystem!"));
	}
}

void UTWIWaveSubsystem::Deinitialize()
{
	Super::Deinitialize();
	GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
	UE_LOG(TWIWaveSubsystem, Log, TEXT("UTWIWaveSubsystem Deinitialized"));
}

/**
 * Registers a spawn zone to the wave subsystem and initializes the process to start the next wave.
 * Only ONE zone can be registered, as we don't stock the spawners inside an array, but in a single variable.
 * @param Zone The spawn zone to register. This is the area where enemy actors will spawn during waves.
 */
void UTWIWaveSubsystem::RegisterSpawnZone(ATWISpawnZone* Zone)
{
	if (!SpawnZone.IsValid())
	{
		SpawnZone = Zone;

		// Search the world for the wall (to stop the waves if no more wall (died))
		TArray<AActor*> FoundWalls;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATWIWall::StaticClass(), FoundWalls);
		if (FoundWalls.Num() > 0)
			TargetWall = Cast<ATWIWall>(FoundWalls[0]);
		else
			UE_LOG(TWIWaveSubsystem, Warning, TEXT("No wall found!"));

		// Initial start (if not this, we wait TimeBetweenWaves before launching the first wave)
		StartNextWave();
		
		GetWorld()->GetTimerManager().SetTimer(
			NextWaveHandle,
			this,
			&UTWIWaveSubsystem::StartNextWave,
			WaveConfig->TimeBetweenWaves,
			true
		);
	}
}

void UTWIWaveSubsystem::StartNextWave()
{
	if (!WaveConfig)
	{
		UE_LOG(TWIWaveSubsystem, Warning, TEXT("No WaveConfig found!"));
		return;
	}
	
	if (!SpawnZone.IsValid())
	{
		UE_LOG(TWIWaveSubsystem, Warning, TEXT("No SpawnZone found!"));
		return;
	}

	if (!IsValid(TargetWall))
	{
		UE_LOG(TWIWaveSubsystem, Warning, TEXT("No TargetWall found! It was most likely destroyed, so we stop all timers for spawning ennemies."));
		GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
		return;
	}

	// Stop the timer of the previous wave if still working
	GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);
	
	WaveIndex++;
	SpawnedEnemies = 0;
	
	UE_LOG(TWIWaveSubsystem, Log, TEXT("Starting wave %d"), WaveIndex);

	// This timer is used to spawn each enemy in one wave with a spawn interval
	float SpawnInterval = GetScaledSpawnRate();
	GetWorld()->GetTimerManager().SetTimer(
		SpawnTimerHandle,
		this,
		&UTWIWaveSubsystem::SpawnEnemyBatch,
		SpawnInterval,
		true
	);
}

void UTWIWaveSubsystem::SpawnEnemyBatch()
{
	if (!WaveConfig->EnemyClass)
	{
		UE_LOG(TWIWaveSubsystem, Warning, TEXT("EnemyClass inside WaveConfig in null"));
		return;
	}

	if (!IsValid(TargetWall))
	{
		UE_LOG(TWIWaveSubsystem, Warning, TEXT("No TargetWall found! It was most likely destroyed, so we stop all timers for spawning ennemies."));
		GetWorld()->GetTimerManager().ClearAllTimersForObject(this);
		return;
	}

	if (SpawnedEnemies >= WaveConfig->EnemiesPerWave)
	{
		UE_LOG(TWIWaveSubsystem, Log, TEXT("Finished spawning all enemies for wave %d"), WaveIndex);
		GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);
		return;
	}

	// Get the half height of the enemy
	float HalfHeight = 0.f;
	if (WaveConfig->EnemyClass)
	{
		if (ATWIEnemy* DefaultEnemy = Cast<ATWIEnemy>(WaveConfig->EnemyClass->GetDefaultObject()))
		{
			if (DefaultEnemy->GetRootComponent())
			{
				FBox Bounds = DefaultEnemy->GetRootComponent()->Bounds.GetBox();
				HalfHeight = Bounds.GetExtent().Z / 2.f;
				HalfHeight += 1.f; // to avoid the enemy touching the ground and not being able to move because of collisions
			}
		}
	}
	
	FVector SpawnLocation = SpawnZone->GetRandomSpawnPoint();
	FHitResult Hit;
	FVector Start = SpawnLocation + FVector(0.f, 0.f, 500.f);
	FVector End = SpawnLocation - FVector(0.f, 0.f, 1000.f);

	FCollisionQueryParams Params;
	Params.bTraceComplex = true;

	// Make the enemy spawn on the ground
	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_WorldStatic, Params))
		SpawnLocation.Z = Hit.Location.Z + HalfHeight;
	else
		SpawnLocation.Z += HalfHeight;
	
	AActor* Enemy = GetWorld()->SpawnActor<ATWIEnemy>(WaveConfig->EnemyClass, SpawnLocation, FRotator::ZeroRotator);
	
	if (ATWIEnemy* EnemyActor = Cast<ATWIEnemy>(Enemy))
	{
		// Apply HP scaling to enemy
		if (EnemyActor->StatComponent)
		{
			float EnemyScaledHP = GetEnemyScaledHP(EnemyActor);
			EnemyActor->StatComponent->SetStat(EStat::MaxHP, EnemyScaledHP);
			EnemyActor->StatComponent->SetStat(EStat::HP, EnemyScaledHP);
			EnemyActor->HalfHeight = HalfHeight;
		}
	}

	SpawnedEnemies++;
}

void UTWIWaveSubsystem::EndGame()
{
	UE_LOG(TWIWaveSubsystem, Log, TEXT("Game Over !"));
	GetWorld()->GetTimerManager().ClearAllTimersForObject(this);

	// Not necesary because enemy stop moving when wall dead
	// UGameplayStatics::SetGamePaused(GetWorld(), true);
}

float UTWIWaveSubsystem::GetEnemyScaledHP(ATWIEnemy* Enemy) const
{
	if (!Enemy || !WaveConfig) return 0.f;

	float Growth = WaveConfig->EnemyHPScaling * WaveIndex;
	float ScaledHP = Enemy->StatComponent->GetStat(EStat::MaxHP) * (1.0f + Growth);

	return ScaledHP;
}

float UTWIWaveSubsystem::GetScaledSpawnRate() const
{
	if (!WaveConfig) return 1.f;

	float Growth = WaveConfig->EnemiesSpawnRateScaling * WaveIndex;
	float ScaledSpawnRate = WaveConfig->TimeBetweenEnemiesSpawn / (1.0f + Growth);
    ScaledSpawnRate = FMath::Max(ScaledSpawnRate, WaveConfig->MinSpawnIntervalBetweenEnemies);

	return ScaledSpawnRate;
}

float UTWIWaveSubsystem::GetTimeBetweenEnemyDamage() const
{
	if (!WaveConfig) return 1.f;

	return WaveConfig->TimeBetweenEnemiesSpawn;
}
