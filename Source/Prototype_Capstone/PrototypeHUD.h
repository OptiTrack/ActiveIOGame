// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "PrototypeHUD.generated.h"

class APrototypeGameModeBase;
class AMousePlayerController;
class UFont;

/**
 * In-game HUD drawn on the canvas: health bar (top left), score (top right),
 * ammo bar with reload progress (bottom left), and the game-over screen.
 * Layout is authored for 1080p and scaled to the current viewport height.
 */
UCLASS()
class PROTOTYPE_CAPSTONE_API APrototypeHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;

protected:
	void DrawHealthBar(const APrototypeGameModeBase& GameMode);
	void DrawScore(const APrototypeGameModeBase& GameMode);
	void DrawAmmoBar(const AMousePlayerController& Controller);
	void DrawGameOver(const APrototypeGameModeBase& GameMode);

	/** Draws a translucent background panel. Position and size are already scaled. */
	void DrawPanel(float X, float Y, float Width, float Height);

	/** Draws text with a drop shadow. Scale is relative to the 1080p layout. */
	void DrawShadowedText(const FString& Text, const FLinearColor& Color, float X, float Y, float Scale);

	/** Size of Text on screen at the given layout scale. */
	FVector2D MeasureText(const FString& Text, float Scale);

	/** Seconds since StartTime in real time, so effects keep animating during game over. */
	float SecondsSince(float StartTime) const;

	/** Viewport height / 1080, recomputed each frame. */
	float UiScale = 1.0f;

	UPROPERTY()
	UFont* HudFont = nullptr;

	/** Health and score last frame, used to trigger the damage flash and score pop. */
	float LastHealth = -1.0f;
	int32 LastScore = 0;
	float DamageFlashStartTime = -1000.0f;
	float ScorePopStartTime = -1000.0f;
};
