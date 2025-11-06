#include "Ability/TWIAbilityContainer.h"
#include "Characters/TWIPlayerController.h"

const FAbilityStat* UTWIAbilityContainer::GetFAbilityStat(EAbilityStat Stat) const
{
	switch (Stat)
	{
		case EAbilityStat::Cooldown: return &Cooldown;
		case EAbilityStat::LifeTime: return &Lifetime;
		case EAbilityStat::Radius:   return &Radius;
		case EAbilityStat::DamagePerTick: return &DamagePerTick;
		default: return nullptr;
	}
}

int32 UTWIAbilityContainer::GetCurrentLevel(EAbilityStat Stat) const
{
	if (const int32* Found = Levels.Find(Stat))
		return *Found;
	return 0;
}

int32 UTWIAbilityContainer::GetNextLevel(EAbilityStat Stat) const
{
	return GetCurrentLevel(Stat) + 1;
}

int32 UTWIAbilityContainer::GetNextUpgradeCost(EAbilityStat Stat) const
{
	int32 NextCost = 0;

	const FAbilityStat* StatData = GetFAbilityStat(Stat);
	if (!StatData || !StatData->CurveCost) return NextCost;

	const UCurveFloat* CostCurve = Cast<UCurveFloat>(StatData->CurveCost);
	if (!CostCurve) return NextCost;
	
	const int32 NextLevel = GetNextLevel(Stat);
	NextCost = FMath::RoundToInt(CostCurve->GetFloatValue(NextLevel));
	
	return NextCost;
}

float UTWIAbilityContainer::GetStatValue(EAbilityStat Stat) const
{
	const FAbilityStat* StatData = GetFAbilityStat(Stat);
	if (!StatData || !StatData->CurveStat) return 0.f;

	if (const UCurveFloat* Curve = Cast<UCurveFloat>(StatData->CurveStat))
		return Curve->GetFloatValue(GetCurrentLevel(Stat));

	return 0.f;
}

float UTWIAbilityContainer::GetNextStatValue(EAbilityStat Stat) const
{
	const FAbilityStat* StatData = GetFAbilityStat(Stat);
	if (!StatData || !StatData->CurveStat) return 0.f;
	
	if (UCurveFloat* Curve = Cast<UCurveFloat>(StatData->CurveStat))
		return Curve->GetFloatValue(GetNextLevel(Stat));
	
	return 0.f;
}

bool UTWIAbilityContainer::CanUpgradeStat(EAbilityStat AbilityStat, int32& OutNextCost) const
{
	OutNextCost = -1;

	const FAbilityStat* StatData = GetFAbilityStat(AbilityStat);
	if (!StatData || !StatData->CurveCost) return false;

	const UCurveFloat* CostCurve = Cast<UCurveFloat>(StatData->CurveCost);
	if (!CostCurve) return false;

	const int32 NextLevel = GetNextLevel(AbilityStat);
	OutNextCost = FMath::RoundToInt(CostCurve->GetFloatValue(NextLevel));

	if (const UWorld* World = GetWorld())
	{
		if (const UTWIResourceSubsystem* Res = World->GetSubsystem<UTWIResourceSubsystem>())
			return Res->GetGold() >= OutNextCost;
	}

	return false;
}

bool UTWIAbilityContainer::CanActivate() const
{
	if (!AbilityClass) return false;
	if (!bPurchased) return false;

	UWorld* World = GetWorld();
	if (!World) return false;

	const float Now = World->GetTimeSeconds();
	if (Now < NextReadyTime) return false;

	return true;
}

void UTWIAbilityContainer::PlaceAndActivate(ATWIPlayerController* InstigatorPC, const FVector& WorldLocation)
{
	if (!InstigatorPC) return;
	UWorld* World = GetWorld();
	if (!World) return;
	if (!CanActivate()) return;

	FActorSpawnParameters Params;
	Params.Owner = InstigatorPC;
	Params.Instigator = InstigatorPC->GetPawn();
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ATWIAbility* Ability = World->SpawnActor<ATWIAbility>(AbilityClass, WorldLocation, FRotator::ZeroRotator, Params);
	if (!Ability) return;

	const float LifeTimeVal = GetStatValue(EAbilityStat::LifeTime);
	const float RadiusVal = GetStatValue(EAbilityStat::Radius);
	const float DamageVal = GetStatValue(EAbilityStat::DamagePerTick);
	const float CooldownVal = GetStatValue(EAbilityStat::Cooldown);

	// todo --> tester que ces trucs marche bien
	Ability->InitializeAbility(WorldLocation, LifeTimeVal, RadiusVal, DamageVal, AbilityClass);
	Ability->ActivateAbility();

	NextReadyTime = World->GetTimeSeconds() + CooldownVal;
}

bool UTWIAbilityContainer::UpgradeStat(EAbilityStat AbilityStat)
{
	int32 NextCost = 0;
	if (!CanUpgradeStat(AbilityStat, NextCost)) return false;

	if (const UWorld* World = GetWorld())
	{
		if (UTWIResourceSubsystem* Res = World->GetSubsystem<UTWIResourceSubsystem>())
		{
			Res->SpendGold(NextCost);
			int32& Level = Levels.FindOrAdd(AbilityStat);
			Level++;
			return true;
		}
	}

	return false;
}
