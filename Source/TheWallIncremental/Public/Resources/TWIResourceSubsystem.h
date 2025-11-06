#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "TWIResourceSubsystem.generated.h"

/**
 * UTWIResourceSubsystem is responsible for handling resource-related functionality, such as
 * adding, spending, and retrieving the current amount of gold. This subsystem can be accessed
 * globally within the game world and is initialized and deinitialized as part of the `UWorldSubsystem`.
 */
UCLASS()
class THEWALLINCREMENTAL_API UTWIResourceSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

private:
	// ====== Variables ======
	int32 Gold = 0;

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// ====== Functions ======
	UFUNCTION(BlueprintCallable, Category = "Resources")
	void AddGold(const int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Resources")
	void SpendGold(const int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Resources")
	int32 GetGold() const { return Gold; }
};
