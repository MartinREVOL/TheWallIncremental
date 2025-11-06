#include "Components/TWIStatComponent.h"

#include "Data/TWILogCategory.h"

UTWIStatComponent::UTWIStatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UTWIStatComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UTWIStatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

float UTWIStatComponent::GetStat(EStat Stat) const
{
	if (HasStat(Stat))
		return Stats[Stat];

	UE_LOG(TWIStatComponent, Error, TEXT("Stat %s not found"), *StaticEnum<EStat>()->GetNameStringByValue(static_cast<int64>(Stat)));
	return 0.0f;
}

bool UTWIStatComponent::HasStat(EStat Stat) const
{
	return Stats.Contains(Stat);
}

void UTWIStatComponent::AddToStat(EStat Stat, float Delta)
{
	if (HasStat(Stat))
		Stats[Stat] += Delta;
}

void UTWIStatComponent::SetStat(EStat Stat, float Value)
{
	if (HasStat(Stat))
		Stats[Stat] = Value;
}

void UTWIStatComponent::InitializeStat(EStat Stat, float Value)
{
	Stats.Add(Stat, Value);
	UE_LOG(TWIStatComponent, Log, TEXT("Stat %s initialized with value %f"), *StaticEnum<EStat>()->GetNameStringByValue(static_cast<int64>(Stat)), Value);
}
