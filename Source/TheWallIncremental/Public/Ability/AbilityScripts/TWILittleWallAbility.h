#pragma once

#include "CoreMinimal.h"
#include "Ability/TWIAbility.h"
#include "Components/StaticMeshComponent.h"
#include "TWILittleWallAbility.generated.h"


UCLASS()
class ATWILittleWallAbility : public ATWIAbility
{
	GENERATED_BODY()

public:
	ATWILittleWallAbility();

	
	UPROPERTY(EditDefaultsOnly, Category="Wall")
	UStaticMesh* DefaultWallMesh = nullptr;

protected:
	virtual void OnActivate() override;

private:
	UPROPERTY(VisibleAnywhere, Category="Wall")
	UStaticMeshComponent* WallMesh = nullptr;

	void SetupWallCollision();
};
