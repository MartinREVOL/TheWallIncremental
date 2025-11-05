#include "Ability/TWIAbilityContainer.h"
#include "Characters/TWIPlayerController.h"

float UTWIAbilityContainer::GetStatValue(EAbilityStat Stat) const
{
	const FAbilityStat* StatData = GetFAbilityStat(Stat);
	if (!StatData || !StatData->CurveStat) return 0.f;

	int32 Level = 1;
	if (const int32* Found = Levels.Find(Stat))
		Level = *Found;

	if (const UCurveFloat* Curve = Cast<UCurveFloat>(StatData->CurveStat))
		return Curve->GetFloatValue(Level);

	return 0.f;
}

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
	Ability->InitializeAbility(WorldLocation, LifeTimeVal, RadiusVal, DamageVal/*, InstigatorPC*/);
	Ability->ActivateAbility();

	NextReadyTime = World->GetTimeSeconds() + CooldownVal;
}

bool UTWIAbilityContainer::UpgradeStat(EAbilityStat AbilityStat)
{
	const FAbilityStat* StatData = GetFAbilityStat(AbilityStat);
	if (!StatData) return false;
	if (!StatData->CurveStat || !StatData->CurveCost) return false;

	int32& Level = Levels.FindOrAdd(AbilityStat);
	const int32 NextLevel = Level + 1;

	const UCurveFloat* CostCurve = Cast<UCurveFloat>(StatData->CurveCost);
	if (!CostCurve) return false;

	const int32 Cost = FMath::RoundToInt(CostCurve->GetFloatValue(NextLevel));

	UWorld* World = GetWorld();
	if (!World) return false;

	if (UTWIResourceSubsystem* Res = World->GetSubsystem<UTWIResourceSubsystem>())
	{
		if (Res->GetGold() < Cost) return false;
		Res->SpendGold(Cost);

		Level = NextLevel;
		return true;
	}

	return false;
}
