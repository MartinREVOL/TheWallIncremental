#include "Characters/TWIPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Ability/TWIAbilityContainer.h"

ATWIPlayerController::ATWIPlayerController()
{
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;
}

void ATWIPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	// Set up input mapping context
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		if (InputMappingContext)
			Subsystem->AddMappingContext(InputMappingContext, 0);

	// Instantiate containers
	AbilityInstances.Empty();
	for (TSubclassOf<UTWIAbilityContainer> AbilityClass : AbilityClasses)
	{
		if (!AbilityClass) continue;
		
		if (UTWIAbilityContainer* NewAbility = NewObject<UTWIAbilityContainer>(this, AbilityClass))
		{
			AbilityInstances.Add(NewAbility);
			if (NewAbility->BuyCost <= 0) NewAbility->bPurchased = true;
		}
	}

	PopulateUIWithAbilities();
}

void ATWIPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* InputComp = Cast<UEnhancedInputComponent>(InputComponent))
		if (UseAbilityAction)
			InputComp->BindAction(UseAbilityAction, ETriggerEvent::Started, this, &ATWIPlayerController::OnPrimaryClick);
}

void ATWIPlayerController::OnPrimaryClick()
{
	if (!CurrentAbility) return;

	FVector HitLocation;
	if (GetMouseWorldHit(HitLocation))
	{
		CurrentAbility->PlaceAndActivate(this, HitLocation);
	}
}

bool ATWIPlayerController::GetMouseWorldHit(FVector& OutLocation) const
{
	FHitResult Hit;
	if (GetHitResultUnderCursor(ECC_Visibility, false, Hit))
	{
		OutLocation = Hit.ImpactPoint;
		return true;
	}
	return false;
}

void ATWIPlayerController::SelectAbility(UTWIAbilityContainer* Ability)
{
	CurrentAbility = Ability;
}
