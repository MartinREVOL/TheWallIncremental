#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "Components/TWIStatComponent.h"
#include "GameFramework/Actor.h"
#include "TWIWall.generated.h"

/**
 * This class provides functionality for managing the wall's health, handling damage,
 * and responding to destruction. It includes collision and mesh components as well as an embedded stat component for handling wall stats such as health.
 */
UCLASS()
class THEWALLINCREMENTAL_API ATWIWall : public AActor
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	// ====== Components ======
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wall")
	UBoxComponent* CollisionBox ;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wall")
	UStaticMeshComponent* MeshComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wall")
	UTWIStatComponent* StatComponent;

public:
	ATWIWall();
	virtual void Tick(float DeltaTime) override;

	// ====== Functions ======
	UFUNCTION(BlueprintCallable, Category = "Wall")
	void ReceiveDamage(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Wall")
	bool IsAlive() const;

	UFUNCTION(BlueprintCallable, Category = "Wall")
	void DestroyWall();
	
	UFUNCTION(BlueprintCallable, Category = "Wall")
	void OnWallDestroyed(AActor* DestroyedActor);
};
