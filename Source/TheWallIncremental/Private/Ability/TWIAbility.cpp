#include "Ability/TWIAbility.h"

#include "Ability/AbilityScripts/TWILittleWallAbility.h"
#include "Characters/TWIEnemy.h"
#include "Components/SphereComponent.h"

ATWIAbility::ATWIAbility()
{
	PrimaryActorTick.bCanEverTick = true;

	Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	RootComponent = Sphere;
	Sphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Sphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	Sphere->SetGenerateOverlapEvents(false);
}

void ATWIAbility::InitializeAbility(const FVector& InTarget, float InLifetime, float InRadius, float InDamagePerTick, const TSubclassOf<ATWIAbility> AbilityClass)
{
	Target = InTarget;
	Lifetime = InLifetime;
	Radius = InRadius;
	DamagePerTick = InDamagePerTick;
	SetActorLocation(Target);

	// If the ability is not of type ATWILittleWallAbility, draw a debug sphere to visualize the AOE.
	// Not useful for Little Wall Ability because it is a wall, and rectangular.
	if (!AbilityClass->IsChildOf(ATWILittleWallAbility::StaticClass()))
		DrawDebugSphere(GetWorld(), InTarget, Radius, 16, FColor::Green, false, Lifetime);
}

void ATWIAbility::ActivateAbility()
{
	// Check if the area of effect (AOE) should be used and configure the sphere's collision properties.
	if (bUseArea && Sphere)
	{
		Sphere->SetWorldLocation(Target);
		Sphere->SetSphereRadius(Radius);
		Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		Sphere->SetCollisionResponseToAllChannels(ECR_Ignore);
		Sphere->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
		Sphere->SetGenerateOverlapEvents(true);

		// Register handlers for begin and end overlap events.
		Sphere->OnComponentBeginOverlap.AddDynamic(this, &ATWIAbility::HandleBeginOverlap);
		Sphere->OnComponentEndOverlap.AddDynamic(this, &ATWIAbility::HandleEndOverlap);
	}
	
	OnActivate(); // Custom activation logic, defined in Blueprint or subclasses.
}

void ATWIAbility::DestroyAbility()
{
	OnEnd(); // Calls a custom cleanup logic, useful for releasing resources or stopping effects.
	Destroy();
}

void ATWIAbility::BeginPlay()
{
	Super::BeginPlay();
}

void ATWIAbility::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// Reduce the lifetime with each tick and destroy the ability once the time has expired.
	if (Lifetime > 0.f)
	{
		Lifetime -= DeltaSeconds;
		if (Lifetime <= 0.f)
		{
			if (this->GetClass() != ATWILittleWallAbility::StaticClass())
			{
				DestroyAbility();
			}
			return;
		}
	}
	
	OnLogicAbilityTick(); // Call ability-specific logic implemented in subclasses.
	OnVFXTickAbility(DeltaSeconds); // Handle visual effects updates here. --> not used for not in our case, but useful for future implementation
}

void ATWIAbility::HandleBeginOverlap(UPrimitiveComponent*, AActor* OtherActor, UPrimitiveComponent*, int32, bool, const FHitResult&)
{
	if (!OtherActor || OtherActor == this) return;
	OverlappedActors.Add(OtherActor);
}

void ATWIAbility::HandleEndOverlap(UPrimitiveComponent*, AActor* OtherActor, UPrimitiveComponent*, int32)
{
	if (!OtherActor) return;
	OverlappedActors.Remove(OtherActor);
}

void ATWIAbility::ForEachEnemyInArea(TFunctionRef<void(ATWIEnemy&)> Fn)
{
	for (const TWeakObjectPtr<AActor>& Weak : OverlappedActors)
	{
		if (!Weak.IsValid()) continue;
		if (ATWIEnemy* Enemy = Cast<ATWIEnemy>(Weak.Get()))
		{
			Fn(*Enemy); // Apply the given function to the enemy.
		}
	}
}

void ATWIAbility::DealDamage(AActor* TargetActor, float Amount)
{
	if (!TargetActor || Amount <= 0.f) return;
	if (ATWIEnemy* en = Cast<ATWIEnemy>(TargetActor))
	{
		en->ReceiveDamage(Amount);
	}
}
