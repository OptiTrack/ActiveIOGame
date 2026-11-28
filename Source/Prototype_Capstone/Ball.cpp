// Fill out your copyright notice in the Description page of Project Settings.


#include "Ball.h"
#include "TargetActor.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

namespace
{
	// Score multiplier for ball kills before the ball has been shot (no combo).
	constexpr float UnshotMultiplier = 1.0f;
}

// Sets default values
ABall::ABall()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	RootComponent = CollisionSphere;
	BallMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BallMesh"));
	BallMesh->SetupAttachment(RootComponent);
	CollisionSphere->SetSphereRadius(30.0f);
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionSphere->SetCollisionResponseToAllChannels(ECR_Overlap);
	CollisionSphere->SetGenerateOverlapEvents(true);

	BallMesh->SetRelativeScale3D(FVector(0.6f));
	UStaticMesh* LoadedMesh = LoadObject<UStaticMesh>(
		nullptr,
		TEXT("/Engine/BasicShapes/Sphere.Sphere")
	);
	if (LoadedMesh) BallMesh->SetStaticMesh(LoadedMesh);
	CollisionSphere->OnComponentBeginOverlap.AddDynamic(
		this,
		&ABall::OnBallOverlap
	);
}

// Called when the game starts or when spawned
void ABall::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FVector CurrentPos = GetActorLocation();
	SetActorLocation(CurrentPos + (Velocity * DeltaTime));
	Velocity -= FVector(0.0f, 0.0f, 60.0f) * DeltaTime;

}

float ABall::GetScoreMultiplier() const {
	// The combo only applies to targets hit after the ball has been shot.
	if (!bHasBeenShot || HitCount <= 0) return UnshotMultiplier;
	// HitCount is 1 for the first target, so the first target gets FirstHitMultiplier.
	const int32 ExtraTargets = HitCount - 1;
	return FMath::Min(FirstHitMultiplier + MultiplierStep * ExtraTargets, MaxMultiplier);
}

void ABall::OnShot_Implementation() {
	// Shooting the ball starts a new combo.
	bHasBeenShot = true;
	TargetsHitSinceShot.Reset();
	HitCount = 0;
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (!PC) return;
	FHitResult HitResult;
	if (PC->GetHitResultUnderCursor(
		ECC_Visibility,
		false,
		HitResult
	)) {
		FVector HitDirection = (HitResult.ImpactPoint - GetActorLocation());
		HitDirection.X = 0.0f;
		HitDirection.Normalize();
		Velocity = HitDirection * -100.0f;
		Velocity.Z = Velocity.Z * 0.5;
		Velocity.Z += 110.0f;
		Velocity.X = 0.0f;
	}
}

void ABall::OnBallOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	ATargetActor* HitTarget = Cast<ATargetActor>(OtherActor);
	if (OtherActor == GetOwner()) return;
	if (HitTarget) {
		// Count each target once per shot, before damaging it, so a target that dies
		// from this hit reads the multiplier that includes it.
		if (bHasBeenShot && !TargetsHitSinceShot.Contains(HitTarget)) {
			TargetsHitSinceShot.Add(HitTarget);
			HitCount = TargetsHitSinceShot.Num();
		}
		UGameplayStatics::ApplyDamage(HitTarget, 1.0f, nullptr, this, nullptr);
	}
}
