// Systems/TWIPlayerController.cpp
#include "TheWallIncremental/Public/Characters/TWIPlayerController.h"
#include "TheWallIncremental/Public/Ability/TWIAbilityContainer.h"          // UTWIAbilityContainer
#include "TheWallIncremental/Public/Resources/TWIResourceSubsystem.h"          // UTWIResourceSubSystem
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

ATWIPlayerController::ATWIPlayerController()
{
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Crosshairs;
	CurrentAbility = nullptr;
}

void ATWIPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Instanciate containers
	AbilityInstances.Empty();
	for (TSubclassOf<UTWIAbilityContainer> AbilityClass : AbilityClasses)
	{
		if (!AbilityClass) continue;
		
		if (UTWIAbilityContainer* NewAbility = NewObject<UTWIAbilityContainer>(this, AbilityClass))
			AbilityInstances.Add(NewAbility);
	}

	PopulateUIWithAbilities();
}

void ATWIPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	check(InputComponent);

	// Project Settings > Input : crée ces mappings
	// Action Mappings:
	//   - PrimaryClick -> LeftMouseButton

	InputComponent->BindAction("PrimaryClick", IE_Pressed, this, &ATWIPlayerController::OnPrimaryClickPressed);
}

// -------- Abilities --------

void ATWIPlayerController::SelectAbilityByIndex(int32 Index)
{
	if (AbilityInstances.IsValidIndex(Index))
	{
		CurrentAbility = AbilityInstances[Index];
		// TODO: feedback UI (event/delegate/son)
	}
}

void ATWIPlayerController::SelectAbility(UTWIAbilityContainer* Ability)
{
	if (Ability && AbilityInstances.Contains(Ability))
	{
		CurrentAbility = Ability;
	}
}

// void ATWIPlayerController::UpgradeAbility(uint8 AbilityStatEnumValue)
// {
// 	if (!CurrentAbility) return;
//
// 	if (UTWIResourceSubSystem* Res = GetResourceSubsystem())
// 	{
// 		CurrentAbility->UpgradeStat(AbilityStatEnumValue); // Le container gère les coûts/curves/spend
// 	}
// }

void ATWIPlayerController::TryActivateCurrentAbilityAt(const FVector& WorldLocation)
{
	if (!CurrentAbility) return;

	if (UTWIResourceSubsystem* Res = GetResourceSubsystem())
	{
		if (CurrentAbility->CanActivate(Res))
		{
			CurrentAbility->PlaceAndActivate(this, WorldLocation);
		}
		else
		{
			// TODO: feedback UI cooldown / or insuffisant
		}
	}
}

// -------- Input --------

void ATWIPlayerController::OnPrimaryClickPressed()
{
	FHitResult Hit;
	if (GetMouseGroundHit(Hit))
	{
		TryActivateCurrentAbilityAt(Hit.ImpactPoint);
	}
}

// -------- Helpers --------

bool ATWIPlayerController::GetMouseGroundHit(FHitResult& OutHit) const
{
	// Assure-toi que le sol/lane bloque ECC_Visibility (ou remplace par ton canal personnalisé)
	return GetHitResultUnderCursor(ECC_Visibility, /*bTraceComplex*/ false, OutHit);
}

UTWIResourceSubsystem* ATWIPlayerController::GetResourceSubsystem() const
{
	if (UWorld* W = GetWorld())
	{
		return W->GetSubsystem<UTWIResourceSubsystem>();
	}
	return nullptr;
}
