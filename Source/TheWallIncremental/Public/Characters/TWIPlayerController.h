#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "GameFramework/PlayerController.h"
#include "TWIPlayerController.generated.h"

class UTWIAbilityContainer;

/**
 * Class representing the player controller for the project.
 * This class extends APlayerController and is responsible for handling player input,
 * managing abilities, and interacting with the game's UI.
 */
UCLASS()
class ATWIPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	// ====== Functions ======
	void OnPrimaryClick();
	bool GetMouseWorldHit(FVector& OutLocation) const;
	
public:
	ATWIPlayerController();

	// ====== Variables ======
	UPROPERTY(EditAnywhere, Category="Enhanced Input")
	UInputMappingContext* InputMappingContext;

	UPROPERTY(EditAnywhere, Category="Enhanced Input")
	UInputAction* UseAbilityAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Abilities")
	TArray<TSubclassOf<UTWIAbilityContainer>> AbilityClasses;

	UPROPERTY(BlueprintReadWrite, Category="Abilities")
	TArray<UTWIAbilityContainer*> AbilityInstances;
	
	UPROPERTY(BlueprintReadOnly, Category="Abilities")
	UTWIAbilityContainer* CurrentAbility = nullptr;

	UPROPERTY(BlueprintReadWrite, Category="UI")
	UUserWidget* MainWidget;

	// ====== Functions ======
	UFUNCTION(BlueprintCallable, Category="Abilities")
	void SelectAbility(UTWIAbilityContainer* Ability);
	
	UFUNCTION(BlueprintImplementableEvent, Category="UI")
	void PopulateUIWithAbilities();
};
