#include "Ability/AbilityScripts/TWILittleWallAbility.h"

#include "Data/TWILogCategory.h"

ATWILittleWallAbility::ATWILittleWallAbility()
{
	WallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WallMesh"));
	RootComponent = WallMesh;

	// Configures the wall mesh with movable mobility, basic collision properties, and disabled overlap events.
	WallMesh->SetMobility(EComponentMobility::Movable);
	WallMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	WallMesh->SetCollisionResponseToAllChannels(ECR_Block);
	WallMesh->SetGenerateOverlapEvents(false);

	// Creates a stat component to manage the health and state of the wall.
	StatComponent = CreateDefaultSubobject<UTWIStatComponent>(TEXT("StatComponent"));
	StatComponent->InitializeStat(EStat::MaxHP, 1000.f);
	StatComponent->InitializeStat(EStat::HP, 0.f);

	// Little Wall does not use an area of effect (no overlapping detection).
	bUseArea = false;
}

// Called when the game starts or when spawned
void ATWILittleWallAbility::BeginPlay()
{
	Super::BeginPlay();

	// If the HP stat was removed, we add it again to the map because it is required
	if (!StatComponent->HasStat(EStat::HP))
		StatComponent->InitializeStat(EStat::HP, 0.f);

	// Initialize HP to MaxHP
	float maxHP = StatComponent->GetStat(EStat::MaxHP);
	StatComponent->SetStat(EStat::HP, maxHP);
}

void ATWILittleWallAbility::OnActivate()
{
	SetActorLocation(Target);

	if (DefaultWallMesh && WallMesh->GetStaticMesh() == nullptr)
	{
		WallMesh->SetStaticMesh(DefaultWallMesh);
	}
}

void ATWILittleWallAbility::ReceiveDamage(float Amount)
{
	StatComponent->AddToStat(EStat::HP, -Amount);
	UE_LOG(TWIAbility, Log, TEXT("Little Wall took %f damage"), Amount);
	if (!IsAlive())
		Destroy();
}

bool ATWILittleWallAbility::IsAlive() const
{
	return StatComponent->GetStat(EStat::HP) > 0.f;
}
