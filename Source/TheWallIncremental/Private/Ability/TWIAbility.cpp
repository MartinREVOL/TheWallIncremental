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
	if (!AbilityClass->IsChildOf(ATWILittleWallAbility::StaticClass()))
		DrawDebugSphere(GetWorld(), InTarget, Radius, 16, FColor::Green, false, Lifetime);
}

void ATWIAbility::ActivateAbility()
{
	if (bUseArea && Sphere)
	{
		// const float UseRadius = FMath::Max(10.f, Radius * FMath::Max(0.01f, RadiusMultiplier));
		Sphere->SetWorldLocation(Target);
		Sphere->SetSphereRadius(/*UseRadius*/Radius);
		Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		Sphere->SetCollisionResponseToAllChannels(ECR_Ignore);
		Sphere->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
		Sphere->SetGenerateOverlapEvents(true);
		Sphere->OnComponentBeginOverlap.AddDynamic(this, &ATWIAbility::HandleBeginOverlap);
		Sphere->OnComponentEndOverlap.AddDynamic(this, &ATWIAbility::HandleEndOverlap);
	}
	OnActivate();
}

void ATWIAbility::DestroyAbility()
{
	OnEnd();
	Destroy();
}

void ATWIAbility::BeginPlay()
{
	Super::BeginPlay();
}

void ATWIAbility::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (Lifetime > 0.f)
	{
		Lifetime -= DeltaSeconds;
		if (Lifetime <= 0.f)
		{
			DestroyAbility();
			return;
		}
	}
	
	OnLogicAbilityTick();
	OnVFXTickAbility(DeltaSeconds);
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
			Fn(*Enemy);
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
