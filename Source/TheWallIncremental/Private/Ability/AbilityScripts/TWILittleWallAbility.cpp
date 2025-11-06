#include "Ability/AbilityScripts/TWILittleWallAbility.h"

#include "Data/TWILogCategory.h"

ATWILittleWallAbility::ATWILittleWallAbility()
{
	WallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WallMesh"));
	RootComponent = WallMesh;
	WallMesh->SetMobility(EComponentMobility::Movable);
	WallMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	WallMesh->SetCollisionResponseToAllChannels(ECR_Block);
	WallMesh->SetGenerateOverlapEvents(false);

	StatComponent = CreateDefaultSubobject<UTWIStatComponent>(TEXT("StatComponent"));
	StatComponent->InitializeStat(EStat::MaxHP, 100.f);
	StatComponent->InitializeStat(EStat::HP, 0.f);

	// No Overlap Zone
	bUseArea = false;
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
