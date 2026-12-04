// Fill out your copyright notice in the Description page of Project Settings.


#include "TargetActor.h"
#include "Ball.h"
#include "PrototypeGameModeBase.h"
#include "ScorePopup.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInterface.h"
#include "GameFramework/PlayerController.h"

namespace
{
	// Direct shots score the target's base value with no bonus.
	constexpr float DirectShotMultiplier = 1.0f;
}

// Sets default values
ATargetActor::ATargetActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	TargetMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TargetMesh"));

	RootComponent = TargetMesh;

	TargetMesh->SetWorldScale3D(FVector(0.1f, 0.1f, 0.1f));
	TargetMesh->SetRelativeRotation(FRotator(0.0f, 180.0f, 0.0f));

	TargetMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	TargetMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	TargetMesh->SetGenerateOverlapEvents(true);

	UStaticMesh* LoadedMesh = LoadObject<UStaticMesh>(
		nullptr,
		TEXT("/Game/scifi_drone/StaticMeshes/scifi_drone.scifi_drone")
	);

	if (LoadedMesh) {
		TargetMesh->SetStaticMesh(LoadedMesh);
		UE_LOG(LogTemp, Warning, TEXT("UFO mesh loaded: %s"), *LoadedMesh->GetName());
	} else {
		UE_LOG(LogTemp, Error, TEXT("LoadObject failed to find Target!"));
	}

	KillSound = LoadObject<USoundBase>(
		nullptr, TEXT("/Game/Audio/freesound_community-small-explosion-103779.freesound_community-small-explosion-103779")
	);

	HitFlashMaterial = LoadObject<UMaterialInterface>(
		nullptr, TEXT("/Game/M_HitFlash.M_HitFlash")
	);
}


void ATargetActor::BeginPlay() {
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
	//legacy
	StartLocation = GetActorLocation();
	EndLocation = StartLocation;

	if (bMovesHorizontal != false) {
		EndLocation.Y += 100.0f;
	}
	if (bMovesVertical != false) {
		EndLocation.Z += 75.0f;
	}

}


// Called when the game starts or when spawned
/*void ATargetActor::NotifyActorOnClicked(FKey ButtonPressed)
{
	if (ButtonPressed == EKeys::LeftMouseButton) UGameplayStatics::ApplyDamage(this, 1.0f, nullptr, nullptr, nullptr);
	/*Super::NotifyActorOnClicked(ButtonPressed);

	UE_LOG(LogTemp, Warning, TEXT("Target Was Clicked"));


	if (ButtonPressed != EKeys::LeftMouseButton) {
		return;
	}

	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);

	UE_LOG(LogTemp, Warning, TEXT("Target Should Disappear"));
	GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &ATargetActor::RespawnTarget, 5.0f, false);

	
}*/

void ATargetActor::OnShot_Implementation() {
	if (KillSound) {
		UGameplayStatics::PlaySoundAtLocation(this, KillSound, GetActorLocation());
	}
	UGameplayStatics::ApplyDamage(this, 1.0f, nullptr, nullptr, nullptr);
}

//Called every frame
void ATargetActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsHidden())
	{
		return;
	}
	if (bInit) {
		float eTime = GetWorld()->GetTimeSeconds() - StartTime;
		float NewY = StartPosition.Y;
		float NewZ = StartPosition.Z;
		FVector NewLocation(StartPosition.X, NewY, NewZ);
		switch (MovementSettings.MovementPattern) {
			case ETargetMovementPattern::HorizontalWave:
				NewY += (MovementSettings.MovementSpeed * eTime) * (MovementSettings.bInvertY ? -1 : 1);
				NewZ += (MovementSettings.SecondaryStrength * FMath::Sin(MovementSettings.SecondaryFrequency * eTime));
				NewLocation = FVector(StartPosition.X, NewY, NewZ);
				break;
			case ETargetMovementPattern::DescendingCurve:
				NewY += (MovementSettings.MovementSpeed * eTime * eTime) * (MovementSettings.bInvertY ? -1 : 1);
				NewZ += -(MovementSettings.SecondaryStrength * eTime);
				NewLocation = FVector(StartPosition.X, NewY, NewZ);
				break;
			case ETargetMovementPattern::NoiseWander:
			{
				NewY += (MovementSettings.MovementSpeed * eTime) * (MovementSettings.bInvertY ? -1 : 1);
				const float NoiseInput = (eTime * MovementSettings.SecondaryFrequency) + NoiseSeed;
				NewZ += MovementSettings.SecondaryStrength * FMath::PerlinNoise1D(NoiseInput);
				NewLocation = FVector(StartPosition.X, NewY, NewZ);
				break;
			}
			case ETargetMovementPattern::Loner:
			{
				const FVector DestinationPosition = StartPosition + MovementSettings.DestinationOffset;
				const float ExitStartTime = MovementSettings.EntranceDuration + MovementSettings.WaitDuration;
				const float TotalDuration = ExitStartTime + MovementSettings.ExitDuration;
				if (eTime < MovementSettings.EntranceDuration) {
					//entrance, stupid dumb piecewise
					const float u = FMath::Clamp(eTime / MovementSettings.EntranceDuration, 0.0f, 1.0f);
					const float eu = (1.0f - FMath::Cos(u * PI)) / 2.0f;
					NewLocation = FMath::Lerp(StartPosition, DestinationPosition, eu);
				}
				else if (eTime < ExitStartTime) NewLocation = DestinationPosition;
				else if (eTime < TotalDuration) {
					const float u = FMath::Clamp((eTime - ExitStartTime) / MovementSettings.ExitDuration, 0.0f, 1.0f);
					const float eu = (1.0f - FMath::Cos(u * PI)) / 2.0f;
					NewLocation = FMath::Lerp(DestinationPosition, StartPosition, eu);
				}
				else {
					Destroy();
					return;
				}
				break;
			}
		}

		// Off-screen cleanup for patterns that keep moving sideways.
		// Loner destroys itself when it finishes, and its NewY is never updated, so skip it.
		if (MovementSettings.MovementPattern != ETargetMovementPattern::Loner &&
			(NewY >= MaxY || NewY <= MinY)) {
			Destroy();
			return;
		}

		const float TimeSinceHit = GetWorld()->GetTimeSeconds() - LastHitTime;
		if (KnockbackDuration > 0.0f && TimeSinceHit < KnockbackDuration) {
			const float Alpha = FMath::Sin((TimeSinceHit / KnockbackDuration) * PI);
			NewLocation += KnockbackDirection * KnockbackDistance * Alpha;
		}

		SetActorLocation(NewLocation);
	}
	else {
		//legacy for the targets that were already in the level
		//they dont respawn anymore though
		if (GetWorldTimerManager().IsTimerActive(ReturnTimerHandle)) {
			return;
		}

		FVector Target = bReturning ? StartLocation : EndLocation;
		SetActorLocation(FMath::VInterpConstantTo(GetActorLocation(), Target, DeltaTime, 100.0f));

		if (GetActorLocation().Equals(Target, 1.0f)) {
			GetWorldTimerManager().SetTimer(ReturnTimerHandle, this, &ATargetActor::SwitchDirections, 1.0f, false);
		}
	}
}

void ATargetActor::SwitchDirections() {
	bReturning = !bReturning;
}

void ATargetActor::InitializeMovement(FTargetMovementSettings inMSet) {
	MovementSettings = inMSet;
	StartPosition = GetActorLocation();
	StartTime = GetWorld()->GetTimeSeconds();
	NoiseSeed = FMath::FRandRange(0.0f, 1000.0f);

	bInit = true;
}

float ATargetActor::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) {
	if (bIsDead) return 0.0f;
	CurrentHealth -= DamageAmount;

	if (CurrentHealth <= 0.0f) {
		bIsDead = true;
		KillingDamageCauser = DamageCauser;
		OnDeath();
	}
	else OnHit();
	return DamageAmount;
}

void ATargetActor::OnDeath() {
	AwardScore();
	Destroy();
	return;
}

void ATargetActor::OnHit() {
	if (HitFlashMaterial) {
		if (!GetWorldTimerManager().IsTimerActive(HitFlashTimerHandle)) {
			OriginalMaterials.Reset();
			for (int32 i = 0; i < TargetMesh->GetNumMaterials(); i++) {
				OriginalMaterials.Add(TargetMesh->GetMaterial(i));
				TargetMesh->SetMaterial(i, HitFlashMaterial);
			}
		}
		GetWorldTimerManager().SetTimer(HitFlashTimerHandle, this, &ATargetActor::ClearHitFlash, HitFlashDuration, false);
	}

	if (APlayerController* PC = GetWorld()->GetFirstPlayerController()) {
		FVector CameraLocation;
		FRotator CameraRotation;
		PC->GetPlayerViewPoint(CameraLocation, CameraRotation);
		KnockbackDirection = (GetActorLocation() - CameraLocation).GetSafeNormal();
	}
	LastHitTime = GetWorld()->GetTimeSeconds();
}

void ATargetActor::ClearHitFlash() {
	for (int32 i = 0; i < OriginalMaterials.Num(); i++) {
		TargetMesh->SetMaterial(i, OriginalMaterials[i]);
	}
	OriginalMaterials.Reset();
}

void ATargetActor::AwardScore() {
	APrototypeGameModeBase* GameMode = GetWorld()->GetAuthGameMode<APrototypeGameModeBase>();
	if (!GameMode) return;

	// Ball kills use the ball's combo multiplier; direct shots score base points.
	float Multiplier = DirectShotMultiplier;
	if (const ABall* KillingBall = Cast<ABall>(KillingDamageCauser.Get())) {
		Multiplier = KillingBall->GetScoreMultiplier();
	}

	const int32 Points = GameMode->AddScore(ScoreValue, Multiplier);
	if (Points <= 0) return;

	AScorePopup* Popup = GetWorld()->SpawnActor<AScorePopup>(
		AScorePopup::StaticClass(),
		GetActorLocation(),
		FRotator::ZeroRotator
	);
	if (Popup) Popup->Initialize(Points, Multiplier);
}