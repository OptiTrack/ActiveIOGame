// Fill out your copyright notice in the Description page of Project Settings.


#include "ScorePopup.h"
#include "Components/TextRenderComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

namespace
{
	// Multipliers at or below this are treated as "no multiplier" and not shown.
	constexpr float NoMultiplier = 1.0f;
}

AScorePopup::AScorePopup()
{
	PrimaryActorTick.bCanEverTick = true;

	PopupText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("PopupText"));
	RootComponent = PopupText;

	PopupText->SetHorizontalAlignment(EHTA_Center);
	PopupText->SetVerticalAlignment(EVRTA_TextCenter);
	PopupText->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AScorePopup::BeginPlay()
{
	Super::BeginPlay();

	PopupText->SetWorldSize(TextSize);
	SetLifeSpan(Lifetime);

	// Turn the text toward the camera so it reads correctly from the player's view.
	if (const APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (PC->PlayerCameraManager)
		{
			const FVector ToCamera = PC->PlayerCameraManager->GetCameraLocation() - GetActorLocation();
			SetActorRotation(ToCamera.Rotation());
		}
	}
}

void AScorePopup::Initialize(int32 Points, float Multiplier)
{
	const bool bHasMultiplier = Multiplier > NoMultiplier;
	const FString Label = bHasMultiplier
		? FString::Printf(TEXT("+%d (x%.1f)"), Points, Multiplier)
		: FString::Printf(TEXT("+%d"), Points);

	PopupText->SetText(FText::FromString(Label));
	PopupText->SetTextRenderColor(bHasMultiplier ? MultiplierColor : BaseColor);
}

void AScorePopup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	AddActorWorldOffset(FVector(0.0f, 0.0f, RiseSpeed * DeltaTime));
}
