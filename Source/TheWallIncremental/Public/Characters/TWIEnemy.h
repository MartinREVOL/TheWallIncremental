// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TWIWall.h"
#include "Components/BoxComponent.h"
#include "Components/TWIStatComponent.h"
#include "GameFramework/Actor.h"
#include "TWIEnemy.generated.h"

class ATWILittleWallAbility; 

UCLASS()
class THEWALLINCREMENTAL_API ATWIEnemy : public AActor
{
	GENERATED_BODY()

private:
	// ====== Variables ======
	AActor* TargetWall = nullptr;
	FTimerHandle WallDamageTimerHandle;
	ATWIWall* WallInContact = nullptr;
	FTimerHandle LittleWallDamageTimerHandle;
	ATWILittleWallAbility* LittleWallInContact = nullptr;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// ====== Components ======
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wall")
	UBoxComponent* CollisionBox ;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wall")
	UStaticMeshComponent* MeshComponent;

	// ====== Variables ======
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float DamageOnHit = 10.f;

	UPROPERTY(EditAnywhere, Category="Movement")
	float ExternalDamping = 4.f;
	
	FVector ExternalVelocity = FVector::ZeroVector;

	// ====== Functions ======
	UFUNCTION()
	void OnHitWall(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
	
public:
	ATWIEnemy();
	virtual void Tick(float DeltaTime) override;

	// ====== Components ======
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	UTWIStatComponent* StatComponent;

	// ====== Variables ======
	//inline static float HalfHeight;

	// ====== Functions ======
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void MoveToWall(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void ReceiveDamage(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void DealWallDamage();

	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void DealLittleWallDamage();

	UFUNCTION(BlueprintCallable, Category = "Enemy")
	bool IsAlive() const;

	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void UpgradeHealth(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void DestroyEnemy();

	void AddExternalImpulse(const FVector& Impulse);
	void AddExternalForce(const FVector& Force, float DeltaTime);
};
