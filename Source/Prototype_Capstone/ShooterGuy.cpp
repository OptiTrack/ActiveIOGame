// Fill out your copyright notice in the Description page of Project Settings.


#include "ShooterGuy.h"
#include "Bullet.h"
#include "TimerManager.h"

AShooterGuy::AShooterGuy() {
	MaxHealth = 1.0f;
	UMaterialInterface* ShooterGuyGreenMaterial = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/Material_001Green")
	);

	UMaterialInterface* ShooterGuyBlackMaterial = LoadObject<UMaterialInterface>(
		nullptr,
		TEXT("/Game/Black")
	);


	if (ShooterGuyGreenMaterial && ShooterGuyBlackMaterial)
	{
		TargetMesh->SetMaterial(0, ShooterGuyGreenMaterial);
		TargetMesh->SetMaterial(1, ShooterGuyBlackMaterial);
	}
}

void AShooterGuy::BeginPlay(){
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(
		FireTimerHandler,
		this,
		&AShooterGuy::Fire,
		ShootTimer,
		true
	);

}

void AShooterGuy::Fire() {
	ABullet* SpawnedBullet = GetWorld()->SpawnActor<ABullet>(
		ABullet::StaticClass(),
		GetActorLocation(),
		GetActorRotation()
	);
	GetWorldTimerManager().ClearTimer(FireTimerHandler);
}