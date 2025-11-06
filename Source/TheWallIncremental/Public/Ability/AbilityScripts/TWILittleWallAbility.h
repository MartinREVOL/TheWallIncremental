#pragma once

#include "CoreMinimal.h"
#include "Ability/TWIAbility.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TWIStatComponent.h"
#include "TWILittleWallAbility.generated.h"


UCLASS()
class ATWILittleWallAbility : public ATWIAbility
{
	GENERATED_BODY()

private:
	bool IsAlive() const;

protected:
	virtual void OnActivate() override;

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
