// Fill out your copyright notice in the Description page of Project Settings.


#include "PrototypeHUD.h"
#include "MousePlayerController.h"
#include "PrototypeGameModeBase.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Engine/World.h"

namespace
{
	// Layout is authored at this viewport height and scaled to the real one.
	constexpr float ReferenceHeight = 1080.0f;
	constexpr float ScreenMargin = 32.0f;
	constexpr float PanelPadding = 14.0f;
	constexpr float RowGap = 8.0f;
	constexpr float ShadowOffset = 2.0f;

	constexpr float LabelTextScale = 1.0f;
	constexpr float ScoreTextScale = 2.2f;
	constexpr float GameOverTitleScale = 4.0f;
	constexpr float GameOverTextScale = 1.6f;

	constexpr float HealthSegmentWidth = 56.0f;
	constexpr float HealthSegmentHeight = 22.0f;
	constexpr float HealthSegmentGap = 6.0f;
	// Same thresholds as the old text health bar: yellow at half, red when nearly dead.
	constexpr float HealthWarningFraction = 0.5f;
	constexpr float HealthCriticalFraction = 0.25f;
	constexpr float DamageFlashDuration = 0.35f;
	constexpr float DamageFlashStrength = 0.8f;

	constexpr float AmmoPipWidth = 14.0f;
	constexpr float AmmoPipHeight = 40.0f;
	constexpr float AmmoPipGap = 6.0f;
	// Blinks per second for the "reload" prompt when out of ammo.
	constexpr float EmptyAmmoBlinkRate = 2.5f;
	const TCHAR* const EmptyAmmoPrompt = TEXT("RIGHT-CLICK TO RELOAD");
	const TCHAR* const ReloadingPrompt = TEXT("RELOADING...");

	constexpr float ScorePopDuration = 0.25f;
	// Extra scale at the start of a score pop (0.3 = 30% bigger).
	constexpr float ScorePopExtraScale = 0.3f;

	const FLinearColor PanelColor(0.0f, 0.0f, 0.0f, 0.45f);
	const FLinearColor ShadowColor(0.0f, 0.0f, 0.0f, 0.8f);
	const FLinearColor LabelColor(0.85f, 0.85f, 0.85f, 1.0f);
	const FLinearColor EmptySlotColor(0.12f, 0.12f, 0.12f, 0.9f);
	const FLinearColor HealthyColor(0.2f, 0.85f, 0.3f, 1.0f);
	const FLinearColor WarningColor(1.0f, 0.8f, 0.1f, 1.0f);
	const FLinearColor CriticalColor(0.95f, 0.2f, 0.2f, 1.0f);
	const FLinearColor AmmoColor(1.0f, 0.75f, 0.2f, 1.0f);
	const FLinearColor ReloadColor(0.4f, 0.8f, 1.0f, 1.0f);
	const FLinearColor ScorePopColor(1.0f, 0.85f, 0.2f, 1.0f);
	const FLinearColor GameOverOverlayColor(0.0f, 0.0f, 0.0f, 0.6f);
}

void APrototypeHUD::DrawHUD()
{
	Super::DrawHUD();

	if (!Canvas || !GEngine)
	{
		return;
	}

	UiScale = Canvas->ClipY / ReferenceHeight;
	HudFont = GEngine->GetLargeFont();

	const APrototypeGameModeBase* GameMode = GetWorld()->GetAuthGameMode<APrototypeGameModeBase>();
	const AMousePlayerController* Controller = Cast<AMousePlayerController>(GetOwningPlayerController());

	if (GameMode)
	{
		DrawHealthBar(*GameMode);
		DrawScore(*GameMode);
	}
	if (Controller)
	{
		DrawAmmoBar(*Controller);
	}
	if (GameMode && GameMode->IsGameOver())
	{
		DrawGameOver(*GameMode);
	}
}

void APrototypeHUD::DrawHealthBar(const APrototypeGameModeBase& GameMode)
{
	const float Health = GameMode.GetPlayerHealth();
	const float MaxHealth = GameMode.GetMaxPlayerHealth();

	if (LastHealth >= 0.0f && Health < LastHealth)
	{
		DamageFlashStartTime = GetWorld()->GetRealTimeSeconds();
	}
	LastHealth = Health;

	const int32 Segments = FMath::Max(1, FMath::CeilToInt(MaxHealth));
	const float Fraction = MaxHealth > 0.0f ? Health / MaxHealth : 0.0f;
	FLinearColor FillColor = Fraction > HealthWarningFraction ? HealthyColor
		: (Fraction > HealthCriticalFraction ? WarningColor : CriticalColor);

	const float FlashAlpha = 1.0f - FMath::Clamp(SecondsSince(DamageFlashStartTime) / DamageFlashDuration, 0.0f, 1.0f);
	FillColor = FMath::Lerp(FillColor, FLinearColor::White, FlashAlpha * DamageFlashStrength);

	const float S = UiScale;
	const FString Label = TEXT("HEALTH");
	const FString Value = FString::Printf(TEXT("%d / %d"), FMath::CeilToInt(Health), FMath::CeilToInt(MaxHealth));
	const FVector2D LabelSize = MeasureText(Label, LabelTextScale);
	const FVector2D ValueSize = MeasureText(Value, LabelTextScale);

	const float BarWidth = (Segments * HealthSegmentWidth + (Segments - 1) * HealthSegmentGap) * S;
	// Wide enough for the label and value even when there are only one or two segments.
	const float ContentWidth = FMath::Max(BarWidth, LabelSize.X + ValueSize.X + RowGap * S);
	const float PanelX = ScreenMargin * S;
	const float PanelY = ScreenMargin * S;
	const float ContentX = PanelX + PanelPadding * S;
	const float ContentY = PanelY + PanelPadding * S;
	const float PanelWidth = ContentWidth + 2.0f * PanelPadding * S;
	const float PanelHeight = LabelSize.Y + (RowGap + HealthSegmentHeight + 2.0f * PanelPadding) * S;

	DrawPanel(PanelX, PanelY, PanelWidth, PanelHeight);
	DrawShadowedText(Label, LabelColor, ContentX, ContentY, LabelTextScale);
	DrawShadowedText(Value, FillColor, ContentX + ContentWidth - ValueSize.X, ContentY, LabelTextScale);

	// One segment per point of health; the last one fills partially for fractional health.
	const float BarY = ContentY + LabelSize.Y + RowGap * S;
	for (int32 i = 0; i < Segments; ++i)
	{
		const float SegmentX = ContentX + i * (HealthSegmentWidth + HealthSegmentGap) * S;
		const float SegmentFill = FMath::Clamp(Health - i, 0.0f, 1.0f);
		DrawRect(EmptySlotColor, SegmentX, BarY, HealthSegmentWidth * S, HealthSegmentHeight * S);
		if (SegmentFill > 0.0f)
		{
			DrawRect(FillColor, SegmentX, BarY, HealthSegmentWidth * SegmentFill * S, HealthSegmentHeight * S);
		}
	}
}

void APrototypeHUD::DrawScore(const APrototypeGameModeBase& GameMode)
{
	const int32 Score = GameMode.GetScore();
	if (Score > LastScore)
	{
		ScorePopStartTime = GetWorld()->GetRealTimeSeconds();
	}
	LastScore = Score;

	// Briefly grow and tint the number when points are added.
	const float PopAlpha = 1.0f - FMath::Clamp(SecondsSince(ScorePopStartTime) / ScorePopDuration, 0.0f, 1.0f);
	const float NumberScale = ScoreTextScale * (1.0f + ScorePopExtraScale * PopAlpha);
	const FLinearColor NumberColor = FMath::Lerp(FLinearColor::White, ScorePopColor, PopAlpha);

	const float S = UiScale;
	const FString Label = TEXT("SCORE");
	const FString Number = FString::FromInt(Score);
	const FVector2D LabelSize = MeasureText(Label, LabelTextScale);
	const FVector2D NumberSize = MeasureText(Number, NumberScale);
	// Size the panel from the un-popped number so it doesn't jump during the pop.
	const FVector2D RestingNumberSize = MeasureText(Number, ScoreTextScale);

	const float ContentWidth = FMath::Max(LabelSize.X, RestingNumberSize.X);
	const float PanelWidth = ContentWidth + 2.0f * PanelPadding * S;
	const float PanelHeight = LabelSize.Y + RestingNumberSize.Y + 2.0f * PanelPadding * S;
	const float PanelX = Canvas->ClipX - ScreenMargin * S - PanelWidth;
	const float PanelY = ScreenMargin * S;
	const float RightEdge = PanelX + PanelWidth - PanelPadding * S;
	const float ContentY = PanelY + PanelPadding * S;

	DrawPanel(PanelX, PanelY, PanelWidth, PanelHeight);
	DrawShadowedText(Label, LabelColor, RightEdge - LabelSize.X, ContentY, LabelTextScale);
	// Keep the number right-aligned and vertically centered on its resting position while it pops.
	const float NumberY = ContentY + LabelSize.Y + (RestingNumberSize.Y - NumberSize.Y) * 0.5f;
	DrawShadowedText(Number, NumberColor, RightEdge - NumberSize.X, NumberY, NumberScale);
}

void APrototypeHUD::DrawAmmoBar(const AMousePlayerController& Controller)
{
	const int32 MaxAmmo = FMath::Max(1, Controller.MaxAmmo);
	const int32 Ammo = FMath::Clamp(Controller.Ammo, 0, MaxAmmo);
	const bool bReloading = Controller.bReloading;

	const float S = UiScale;
	const FString Label = TEXT("AMMO");
	// The whole magazine is replaced on reload, so the count is blank until it finishes.
	const FString Value = bReloading
		? FString::Printf(TEXT("- / %d"), MaxAmmo)
		: FString::Printf(TEXT("%d / %d"), Ammo, MaxAmmo);
	FString Status;
	FLinearColor StatusColor = LabelColor;
	if (bReloading)
	{
		Status = ReloadingPrompt;
		StatusColor = ReloadColor;
	}
	else if (Ammo == 0)
	{
		Status = EmptyAmmoPrompt;
		StatusColor = CriticalColor;
	}

	const FVector2D LabelSize = MeasureText(Label, LabelTextScale);
	const FVector2D ValueSize = MeasureText(Value, LabelTextScale);
	// Reserve the widest status line so the panel keeps a fixed size.
	const FVector2D StatusSize = MeasureText(EmptyAmmoPrompt, LabelTextScale);

	const float PipsWidth = (MaxAmmo * AmmoPipWidth + (MaxAmmo - 1) * AmmoPipGap) * S;
	const float ContentWidth = FMath::Max(PipsWidth, FMath::Max(StatusSize.X, LabelSize.X + ValueSize.X + RowGap * S));
	const float PanelWidth = ContentWidth + 2.0f * PanelPadding * S;
	const float PanelHeight = LabelSize.Y + StatusSize.Y + (2.0f * RowGap + AmmoPipHeight + 2.0f * PanelPadding) * S;
	const float PanelX = ScreenMargin * S;
	const float PanelY = Canvas->ClipY - ScreenMargin * S - PanelHeight;
	const float ContentX = PanelX + PanelPadding * S;
	const float ContentY = PanelY + PanelPadding * S;

	DrawPanel(PanelX, PanelY, PanelWidth, PanelHeight);
	DrawShadowedText(Label, LabelColor, ContentX, ContentY, LabelTextScale);
	DrawShadowedText(Value, bReloading ? ReloadColor : AmmoColor, ContentX + ContentWidth - ValueSize.X, ContentY, LabelTextScale);

	// While reloading, the pips refill left to right to show reload progress.
	const float ReloadedPips = Controller.GetReloadProgress() * MaxAmmo;
	const float PipY = ContentY + LabelSize.Y + RowGap * S;
	for (int32 i = 0; i < MaxAmmo; ++i)
	{
		const float PipX = ContentX + i * (AmmoPipWidth + AmmoPipGap) * S;
		DrawRect(EmptySlotColor, PipX, PipY, AmmoPipWidth * S, AmmoPipHeight * S);

		if (bReloading)
		{
			const float PipFill = FMath::Clamp(ReloadedPips - i, 0.0f, 1.0f);
			if (PipFill > 0.0f)
			{
				// Fill from the bottom up, like a magazine being loaded.
				const float FillHeight = AmmoPipHeight * PipFill * S;
				DrawRect(ReloadColor, PipX, PipY + AmmoPipHeight * S - FillHeight, AmmoPipWidth * S, FillHeight);
			}
		}
		else if (i < Ammo)
		{
			DrawRect(AmmoColor, PipX, PipY, AmmoPipWidth * S, AmmoPipHeight * S);
		}
	}

	if (!Status.IsEmpty())
	{
		const bool bBlinkOff = !bReloading && FMath::Frac(GetWorld()->GetRealTimeSeconds() * EmptyAmmoBlinkRate) > 0.5f;
		if (!bBlinkOff)
		{
			DrawShadowedText(Status, StatusColor, ContentX, PipY + (AmmoPipHeight + RowGap) * S, LabelTextScale);
		}
	}
}

void APrototypeHUD::DrawGameOver(const APrototypeGameModeBase& GameMode)
{
	DrawRect(GameOverOverlayColor, 0.0f, 0.0f, Canvas->ClipX, Canvas->ClipY);

	const FString Title = TEXT("GAME OVER");
	const FString ScoreLine = FString::Printf(TEXT("FINAL SCORE  %d"), GameMode.GetScore());
	const FString RestartLine = TEXT("Restarting...");
	const FVector2D TitleSize = MeasureText(Title, GameOverTitleScale);
	const FVector2D ScoreSize = MeasureText(ScoreLine, GameOverTextScale);
	const FVector2D RestartSize = MeasureText(RestartLine, LabelTextScale);

	const float S = UiScale;
	const float CenterX = Canvas->ClipX * 0.5f;
	const float TotalHeight = TitleSize.Y + ScoreSize.Y + RestartSize.Y + 2.0f * RowGap * S;
	float Y = (Canvas->ClipY - TotalHeight) * 0.5f;

	DrawShadowedText(Title, CriticalColor, CenterX - TitleSize.X * 0.5f, Y, GameOverTitleScale);
	Y += TitleSize.Y + RowGap * S;
	DrawShadowedText(ScoreLine, FLinearColor::White, CenterX - ScoreSize.X * 0.5f, Y, GameOverTextScale);
	Y += ScoreSize.Y + RowGap * S;
	DrawShadowedText(RestartLine, LabelColor, CenterX - RestartSize.X * 0.5f, Y, LabelTextScale);
}

void APrototypeHUD::DrawPanel(float X, float Y, float Width, float Height)
{
	DrawRect(PanelColor, X, Y, Width, Height);
}

void APrototypeHUD::DrawShadowedText(const FString& Text, const FLinearColor& Color, float X, float Y, float Scale)
{
	const float ScreenScale = Scale * UiScale;
	const float Offset = ShadowOffset * UiScale;
	DrawText(Text, ShadowColor, X + Offset, Y + Offset, HudFont, ScreenScale);
	DrawText(Text, Color, X, Y, HudFont, ScreenScale);
}

FVector2D APrototypeHUD::MeasureText(const FString& Text, float Scale)
{
	float Width = 0.0f;
	float Height = 0.0f;
	GetTextSize(Text, Width, Height, HudFont, Scale * UiScale);
	return FVector2D(Width, Height);
}

float APrototypeHUD::SecondsSince(float StartTime) const
{
	return GetWorld()->GetRealTimeSeconds() - StartTime;
}
