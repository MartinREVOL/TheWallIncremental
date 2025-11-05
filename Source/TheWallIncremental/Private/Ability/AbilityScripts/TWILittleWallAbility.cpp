#include "Ability/AbilityScripts/TWILittleWallAbility.h"

ATWILittleWallAbility::ATWILittleWallAbility()
{
	WallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WallMesh"));
	WallMesh->SetupAttachment(RootComponent);

	// Bloquant par défaut
	SetupWallCollision();

	// On n'utilise pas de zone d'overlap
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

void ATWILittleWallAbility::SetupWallCollision()
{
	WallMesh->SetMobility(EComponentMobility::Movable);
	WallMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	WallMesh->SetCollisionResponseToAllChannels(ECR_Block);
	WallMesh->SetGenerateOverlapEvents(false);
}
