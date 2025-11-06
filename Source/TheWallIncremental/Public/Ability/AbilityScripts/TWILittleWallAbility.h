#pragma once

#include "CoreMinimal.h"
#include "Ability/TWIAbility.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TWIStatComponent.h"
#include "TWILittleWallAbility.generated.h"

/**
 * Represents an ability to create a small defensive wall in the game.
 *
 * This class inherits from ATWIAbility and implements functionality to activate
 * a defensive wall, process damage, and manage wall statistics using its components.
 */
UCLASS()
class ATWILittleWallAbility : public ATWIAbility
{
	GENERATED_BODY()

private:
	// ====== Variables ======
	bool IsAlive() const;

protected:
	// ====== Functions ======
	virtual void OnActivate() override;

	virtual void BeginPlay() override;

public:
	ATWILittleWallAbility();

	// ====== Components ======
	UPROPERTY(VisibleAnywhere, Category="Little Wall")
	UStaticMeshComponent* WallMesh = nullptr;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Little Wall")
	UTWIStatComponent* StatComponent;
	
	UPROPERTY(VisibleAnywhere, Category="Little Wall")
	UStaticMesh* DefaultWallMesh = nullptr;

	// ====== Functions ======
	UFUNCTION(BlueprintCallable, Category = "Little Wall")
	void ReceiveDamage(float Amount);
};
