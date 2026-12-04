// Fill out your copyright notice in the Description page of Project Settings.


#include "BallGuy.h"
#include "Ball.h"

ABallGuy::ABallGuy() {
	MaxHealth = 3.0f;
	UMaterialInterface* BallGuyBlueMaterial = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/Material_001Blue")
	);
	UMaterialInterface* BallGuyBlackMaterial = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/Black")
	);

	if (BallGuyBlueMaterial && BallGuyBlackMaterial)
	{
		TargetMesh->SetMaterial(0, BallGuyBlueMaterial);
		TargetMesh->SetMaterial(1, BallGuyBlackMaterial);
	}
}

void ABallGuy::OnDeath() {
	UE_LOG(LogTemp, Warning, TEXT("Oh no, BallGuy is dead!"));
	FActorSpawnParameters SpawnParams;
	FVector SpawnLocation = GetActorLocation();
	SpawnLocation.X = bInit ? StartPosition.X : StartLocation.X; // ignore knockback depth
	SpawnParams.Owner = this;
	ABall* SpawnedBall = GetWorld()->SpawnActor<ABall>(
		ABall::StaticClass(),
		SpawnLocation,
		GetActorRotation(),
		SpawnParams
	);
	if (SpawnedBall) SpawnedBall->Velocity += FVector(0.0f, FMath::RandRange(-30.0f, 30.0f), 20.0f);
	// Base OnDeath awards the score and destroys this actor.
	Super::OnDeath();
}