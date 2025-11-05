// Fill out your copyright notice in the Description page of Project Settings.


#include "TheWallIncremental/Public/Characters/TWIEnemy.h"

#include "Ability/AbilityScripts/TWILittleWallAbility.h"
#include "Characters/TWIWall.h"
#include "Data/TWILogCategory.h"
#include "Kismet/GameplayStatics.h"
#include "Resources/TWIResourceSubsystem.h"
#include "Wave/TWIWaveSubsystem.h"


// Sets default values
ATWIEnemy::ATWIEnemy()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CollisionBox  = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	SetRootComponent(CollisionBox);
	CollisionBox->SetBoxExtent(FVector(100.f, 100.f, 100.f));
	CollisionBox->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	CollisionBox->OnComponentHit.AddDynamic(this, &ATWIEnemy::OnHitWall);

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(CollisionBox);

	StatComponent = CreateDefaultSubobject<UTWIStatComponent>(TEXT("StatComponent"));
	StatComponent->InitializeStat(EStat::MaxHP, 100.f);
	StatComponent->InitializeStat(EStat::HP, 0.f);
	StatComponent->InitializeStat(EStat::MaxSpeed, 200.f);
	StatComponent->InitializeStat(EStat::Speed, 0.f);
	StatComponent->InitializeStat(EStat::MinSpeed, 100.f);
}

// Called when the game starts or when spawned
void ATWIEnemy::BeginPlay()
{
	Super::BeginPlay();

	// If the HP stat was removed, we add it again to the map because it is required
	if (!StatComponent->HasStat(EStat::HP))
		StatComponent->InitializeStat(EStat::HP, 0.f);
	// If the Speed stat was removed, we add it again to the map because it is required
	if (!StatComponent->HasStat(EStat::Speed))
		StatComponent->InitializeStat(EStat::Speed, 0.f);

	// Initialize Speed to random value between MinSpeed and MaxSpeed
	float randomSpeed = FMath::RandRange(StatComponent->GetStat(EStat::MinSpeed), StatComponent->GetStat(EStat::MaxSpeed));
	StatComponent->SetStat(EStat::Speed, randomSpeed);

	// Search the world for the target
	TArray<AActor*> FoundWalls;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATWIWall::StaticClass(), FoundWalls);
	if (FoundWalls.Num() > 0)
		TargetWall = Cast<ATWIWall>(FoundWalls[0]);
	else
		UE_LOG(TWIEnemy, Warning, TEXT("No wall found for enemy to move toward!"));

	if (!TargetWall) return;

	// Initialize the direction in which the enemy will go towards
	FVector WallForward = TargetWall->GetActorForwardVector();
	FVector EnemyForward = -WallForward;
	SetActorRotation(EnemyForward.Rotation());

	// FBox Bounds = GetRootComponent()->Bounds.GetBox();
	// HalfHeight = Bounds.GetExtent().Z / 2.f;
	// HalfHeight += 1.f;
}

// Called every frame
void ATWIEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	MoveToWall(DeltaTime);
}



void ATWIEnemy::MoveToWall(float DeltaTime)
{
	const float Speed = StatComponent->GetStat(EStat::Speed);
	const FVector DesiredVel = GetActorForwardVector() * Speed;

	if (!ExternalVelocity.IsNearlyZero())
		AddActorWorldOffset(ExternalVelocity * DeltaTime, false);

	AddActorWorldOffset(DesiredVel * DeltaTime, true);

	ExternalVelocity = FMath::VInterpTo(ExternalVelocity, FVector::ZeroVector, DeltaTime, ExternalDamping);
}

void ATWIEnemy::ReceiveDamage(float Amount)
{
	StatComponent->AddToStat(EStat::HP, -Amount);
	UE_LOG(TWIEnemy, Log, TEXT("Enemy took %f damage"), Amount);
	if (!IsAlive())
		DestroyEnemy();
}

void ATWIEnemy::DealWallDamage()
{
	if (!IsAlive() || !WallInContact || !IsValid(WallInContact))
	{
		GetWorld()->GetTimerManager().ClearTimer(WallDamageTimerHandle);
		WallInContact = nullptr;
		return;
	}

	WallInContact->ReceiveDamage(DamageOnHit);
	UE_LOG(TWIEnemy, Log, TEXT("Enemy dealing %f damage to wall"), DamageOnHit);
}

void ATWIEnemy::DealLittleWallDamage()
{
	if (!IsAlive() || !LittleWallInContact || !LittleWallInContact)
	{
		GetWorld()->GetTimerManager().ClearTimer(LittleWallDamageTimerHandle);
		LittleWallInContact = nullptr;
		return;
	}

	// LittleWallInContact->ReceiveDamage(DamageOnHit);
	UE_LOG(TWIEnemy, Log, TEXT("Enemy dealing %f damage to little wall"), DamageOnHit);
}

bool ATWIEnemy::IsAlive() const
{
	return StatComponent->GetStat(EStat::HP) > 0.f;
}

void ATWIEnemy::UpgradeHealth(float Amount)
{
	StatComponent->AddToStat(EStat::HP, Amount);
}

void ATWIEnemy::DestroyEnemy()
{
	UE_LOG(TWIEnemy, Log, TEXT("Enemy Destroyed"));
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearAllTimersForObject(this);
		const int Min = World->GetSubsystem<UTWIWaveSubsystem>()->GetMinGoldWhenEnemyKilled();
		const int Max = World->GetSubsystem<UTWIWaveSubsystem>()->GetMaxGoldWhenEnemyKilled();
		const int RandomGold = FMath::RandRange(Min, Max);
		World->GetSubsystem<UTWIResourceSubsystem>()->AddGold(RandomGold);
	}
	Destroy();
}

void ATWIEnemy::OnHitWall(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,	FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor && OtherActor->IsA(ATWIWall::StaticClass()))
	{
		ATWIWall* Wall = Cast<ATWIWall>(OtherActor);
		if (!Wall) return;

		WallInContact = Wall;

		if (!GetWorld()->GetTimerManager().IsTimerActive(WallDamageTimerHandle))
		{
			GetWorld()->GetTimerManager().SetTimer(
				WallDamageTimerHandle,
				this,
				&ATWIEnemy::DealWallDamage,
				GetWorld()->GetSubsystem<UTWIWaveSubsystem>()->GetTimeBetweenEnemyDamage(),
				false
				);
		}
	}
	else if (OtherActor && OtherActor->IsA(ATWILittleWallAbility::StaticClass()))
	{
		ATWILittleWallAbility* LittleWall = Cast<ATWILittleWallAbility>(OtherActor);
		if (!LittleWall) return;
	
		LittleWallInContact = LittleWall;
	
		if (!GetWorld()->GetTimerManager().IsTimerActive(LittleWallDamageTimerHandle))
		{
			GetWorld()->GetTimerManager().SetTimer(
				LittleWallDamageTimerHandle,
				this,
				&ATWIEnemy::DealLittleWallDamage,
				GetWorld()->GetSubsystem<UTWIWaveSubsystem>()->GetTimeBetweenEnemyDamage(),
				false
				);
		}
	}
}

void ATWIEnemy::AddExternalImpulse(const FVector& Impulse)
{
	ExternalVelocity += Impulse;
}

void ATWIEnemy::AddExternalForce(const FVector& Force, float DeltaTime)
{
	ExternalVelocity += Force * DeltaTime;
}


