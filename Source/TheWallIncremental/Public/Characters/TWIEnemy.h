#pragma once

#include "CoreMinimal.h"
#include "TWIWall.h"
#include "Components/BoxComponent.h"
#include "Components/TWIStatComponent.h"
#include "GameFramework/Actor.h"
#include "TWIEnemy.generated.h"

class ATWILittleWallAbility;

/**
 * ATWIEnemy is an actor class that represents an enemy in the game.
 * It moves toward a target wall and interacts with various environmental objects,
 * participating in combat mechanics such as dealing damage or receiving damage.
 */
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
	FVector ExternalVelocity = FVector::ZeroVector;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// ====== Components ======
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy")
	UBoxComponent* CollisionBox ;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy")
	UStaticMeshComponent* MeshComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, BlueprintGetter=GetStatComponent, Category = "Enemy")
	UTWIStatComponent* StatComponent;

	// ====== Variables ======
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float DamageOnHit = 10.f;

	UPROPERTY(EditAnywhere, Category="Enemy")
	float ExternalDamping = 4.f;

	// ====== Functions ======
	UFUNCTION()
	void OnHitWall(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
	
public:
	ATWIEnemy();
	virtual void Tick(float DeltaTime) override;

	// ====== Variables ======
	float HalfHeight = 0.f;

	// ====== Functions ======
	UFUNCTION(BlueprintCallable, Category="Enemy")
	UTWIStatComponent* GetStatComponent() const { return StatComponent; }
	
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
	void DestroyEnemy();

	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void AddExternalForce(const FVector& Force);
};
