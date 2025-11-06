#pragma once

#include "CoreMinimal.h"
#include "TWIAbility.h"
#include "Data/Types.h"
#include "TWIAbilityContainer.generated.h"

/**
 * UTWIAbilityContainer is a blueprintable UObject that functions as a container for handling ability information
 * and functionality.
 */
UCLASS(BlueprintType, Blueprintable)
class UTWIAbilityContainer : public UObject
{
	GENERATED_BODY()
	
protected:
	// ====== Functions ======
	const FAbilityStat* GetFAbilityStat(EAbilityStat Stat) const;
	int32 GetCurrentLevel(EAbilityStat Stat) const;
	int32 GetNextLevel(EAbilityStat Stat) const;

public:
	// ====== Variables ======
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Abilities")
	FString AbilityName = "No Name";
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Ability")
	TSubclassOf<ATWIAbility> AbilityClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Ability")
	int32 BuyCost = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ability")
	FAbilityStat Cooldown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ability")
	FAbilityStat Lifetime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ability")
	FAbilityStat Radius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ability")
	FAbilityStat DamagePerTick;

	UPROPERTY(BlueprintReadWrite, Category="Ability")
	bool bPurchased = false;
	
	UPROPERTY(BlueprintReadOnly, Category="Runtime")
	TMap<EAbilityStat, int32> Levels;

	UPROPERTY(BlueprintReadOnly, Category="Runtime")
	float NextReadyTime = 0.f;
	
	// ====== Functions ======
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="Ability")
	int32 GetNextUpgradeCost(EAbilityStat Stat) const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="Ability")
	float GetStatValue(EAbilityStat Stat) const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category="Ability")
	float GetNextStatValue(EAbilityStat Stat) const;

	UFUNCTION(BlueprintCallable, BlueprintPure, Category="Ability")
	bool CanUpgradeStat(EAbilityStat AbilityStat, int32& OutNextCost) const;
	
	UFUNCTION(BlueprintCallable, Category="Ability")
	bool CanActivate() const;

	UFUNCTION(BlueprintCallable, Category="Ability")
	void PlaceAndActivate(ATWIPlayerController* InstigatorPC, const FVector& WorldLocation);

	UFUNCTION(BlueprintCallable, Category="Ability")
	bool UpgradeStat(EAbilityStat AbilityStat);
};
