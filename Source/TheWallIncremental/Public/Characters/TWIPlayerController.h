#pragma once

#include "CoreMinimal.h"
#include "InputMappingContext.h"
#include "GameFramework/PlayerController.h"
#include "TWIPlayerController.generated.h"

class UTWIAbilityContainer;

UCLASS()
class ATWIPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	void OnPrimaryClick();
	bool GetMouseWorldHit(FVector& OutLocation) const;
	
public:
	ATWIPlayerController();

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

	UFUNCTION(BlueprintCallable, Category="Abilities")
	void SelectAbility(UTWIAbilityContainer* Ability);
	
	UFUNCTION(BlueprintImplementableEvent, Category="UI")
	void PopulateUIWithAbilities();
};
