// Fill out your copyright notice in the Description page of Project Settings.


#include "PrototypeGameModeBase.h"
#include "MousePlayerController.h"
#include "PrototypeHUD.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

APrototypeGameModeBase::APrototypeGameModeBase() {
	PlayerControllerClass = AMousePlayerController::StaticClass();
	HUDClass = APrototypeHUD::StaticClass();
}

void APrototypeGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	PlayerHealth = MaxPlayerHealth;
	Score = 0;
	bGameOver = false;
}

int32 APrototypeGameModeBase::AddScore(int32 BasePoints, float Multiplier)
{
	if (bGameOver)
	{
		return 0;
	}

	const int32 Points = FMath::RoundToInt(BasePoints * Multiplier);
	Score += Points;
	UE_LOG(LogTemp, Log, TEXT("Scored %d (%d x %.1f). Score: %d"), Points, BasePoints, Multiplier, Score);
	return Points;
}

void APrototypeGameModeBase::DamagePlayer(float Amount)
{
	if (bGameOver)
	{
		return;
	}

	PlayerHealth = FMath::Max(0.0f, PlayerHealth - Amount);
	UE_LOG(LogTemp, Warning, TEXT("Player took %.1f damage. Health: %.1f / %.1f"), Amount, PlayerHealth, MaxPlayerHealth);

	if (PlayerHealth <= 0.0f)
	{
		GameOver();
	}
}

void APrototypeGameModeBase::GameOver()
{
	bGameOver = true;
	UE_LOG(LogTemp, Warning, TEXT("Game over."));
	GetWorldTimerManager().SetTimer(RestartTimerHandle, this, &APrototypeGameModeBase::RestartGame, RestartDelay, false);
}

void APrototypeGameModeBase::RestartGame()
{
	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
}
