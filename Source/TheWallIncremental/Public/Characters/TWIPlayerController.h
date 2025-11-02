#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Resources/TWIResourceSubsystem.h"
#include "TWIPlayerController.generated.h"

class UTWIAbilityContainer;

UCLASS()
class ATWIPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	void OnPrimaryClickPressed();
	bool GetMouseGroundHit(FHitResult& OutHit) const;
	UTWIResourceSubsystem* GetResourceSubsystem() const;
	
public:
	ATWIPlayerController();

	// --- Abilities ----
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Abilities")
	TArray<TSubclassOf<UTWIAbilityContainer>> AbilityClasses;

	UPROPERTY(BlueprintReadWrite, Category="Abilities")
	TArray<UTWIAbilityContainer*> AbilityInstances;
	
	/** Ability sélectionnée courante */
	UPROPERTY(BlueprintReadOnly, Category="Abilities")
	UTWIAbilityContainer* CurrentAbility = nullptr;

	UPROPERTY(BlueprintReadWrite, Category="UI")
	UUserWidget* MainWidget;

	/** Sélectionne une ability par index (pour des boutons UI) */
	UFUNCTION(BlueprintCallable, Category="Abilities")
	void SelectAbilityByIndex(int32 Index);

	/** Sélectionne une ability directement (si tu passes une ref depuis l’UI) */
	UFUNCTION(BlueprintCallable, Category="Abilities")
	void SelectAbility(UTWIAbilityContainer* Ability);

	/** Tente d’activer l’ability courante à l’endroit cliqué */
	UFUNCTION(BlueprintCallable, Category="Abilities")
	void TryActivateCurrentAbilityAt(const FVector& WorldLocation);
	
	UFUNCTION(BlueprintImplementableEvent, Category="Abilities")
	void PopulateUIWithAbilities();
};
