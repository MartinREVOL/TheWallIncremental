#pragma once

#include "CoreMinimal.h"
#include "Curves/CurveBase.h"
#include "Types.generated.h"

/**
 * This enum is used to represent different stat categories for an entity,
 * such as health and speed parameters. Each entry corresponds to a specific stat.
 *
 * The underlying type is uint8.
 */
UENUM(BlueprintType)
enum class EStat : uint8
{
	MinHP,
	HP,
	MaxHP,
	MinSpeed,
	Speed,
	MaxSpeed
};

/**
 * Enum representing specific ability-related statistics for gameplay.
 * Each enumerator corresponds to an individual characteristic of an ability,
 * such as cooldown duration, lifetime, area of effect, or damage over time.
 *
 * The underlying type is uint8.
 */
UENUM(BlueprintType)
enum class EAbilityStat : uint8
{
	Cooldown,
	LifeTime,
	Radius,
	DamagePerTick
};

/**
 * A structure that defines the statistical parameters for an ability, including its type
 * and associated curves for adjusting its value and cost over different levels.
 *
 * This structure is used to represent and manage level-based progression and scaling
 * of abilities in a game.
 */
USTRUCT(BlueprintType)
struct FAbilityStat
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	EAbilityStat Stat = EAbilityStat::Cooldown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	UCurveBase* CurveStat = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	UCurveBase* CurveCost = nullptr;
};