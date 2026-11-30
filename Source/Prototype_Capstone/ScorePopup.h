// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ScorePopup.generated.h"

class UTextRenderComponent;

/**
 * Floating "+points" text spawned where a target dies. Faces the camera,
 * drifts upward, and destroys itself after a short lifetime.
 */
UCLASS()
class PROTOTYPE_CAPSTONE_API AScorePopup : public AActor
{
	GENERATED_BODY()

public:
	AScorePopup();

	/** Sets the text and color. Multipliers above 1 are shown next to the points. */
	void Initialize(int32 Points, float Multiplier);

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Popup")
	UTextRenderComponent* PopupText;

	/** Seconds the popup stays on screen. */
	UPROPERTY(EditAnywhere, Category = "Popup")
	float Lifetime = 1.0f;

	/** Units per second the popup drifts upward. */
	UPROPERTY(EditAnywhere, Category = "Popup")
	float RiseSpeed = 60.0f;

	UPROPERTY(EditAnywhere, Category = "Popup")
	float TextSize = 40.0f;

	/** Color for kills with no multiplier (direct shots). */
	UPROPERTY(EditAnywhere, Category = "Popup")
	FColor BaseColor = FColor::White;

	/** Color for kills with a ball multiplier. */
	UPROPERTY(EditAnywhere, Category = "Popup")
	FColor MultiplierColor = FColor::Yellow;
};
