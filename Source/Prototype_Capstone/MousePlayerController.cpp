// Fill out your copyright notice in the Description page of Project Settings.


#include "MousePlayerController.h"
#include "Shootable.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

void AMousePlayerController::BeginPlay() {
	Super::BeginPlay();

	UE_LOG(LogTemp, Warning, TEXT("MOUSE PLAYER CONTROLLER Started"));

    LaserSound = LoadObject<USoundBase>(
        nullptr, TEXT("/Game/Audio/soundza-small-laser-3.soundza-small-laser-3")
    );

    BGMusic = LoadObject<USoundBase>(
        nullptr, TEXT("/Game/Audio/freesound_community-chill-drum-loop-6887.freesound_community-chill-drum-loop-6887")
    );

    if (BGMusic) {
        UGameplayStatics::PlaySound2D(this, BGMusic, 0.5f, 1.0f);
    }
    else {
        UE_LOG(LogTemp, Error, TEXT("Background audio not loaded"));
    }
    
    bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;

	FInputModeGameAndUI InputMode;
	SetInputMode(InputMode);
    SetIgnoreLookInput(true);
    SetIgnoreMoveInput(true);
}

void AMousePlayerController::PlayerTick(float DeltaTime)
{
    Super::PlayerTick(DeltaTime);

    if (WasInputKeyJustPressed(EKeys::LeftMouseButton) && Ammo > 0 && !bReloading)
    {
        if (LaserSound) {
            UGameplayStatics::PlaySound2D(this, LaserSound);
        }
        Ammo--;
        FHitResult Hit;
        GetHitResultUnderCursor(ECC_Visibility, false, Hit);

        /*if (Hit.bBlockingHit)
        { 
            UE_LOG(LogTemp, Warning, TEXT("HIT: %s"), *Hit.GetActor()->GetName());
        }
        else
        {
            UE_LOG(LogTemp, Warning, TEXT("NOTHING HIT"));
        }*/
        if (Hit.bBlockingHit) {
            AActor* HitActor = Hit.GetActor();
            if (HitActor && HitActor->Implements<UShootable>()) {
                IShootable::Execute_OnShot(HitActor);
            }
        }
    }

    if (WasInputKeyJustPressed(EKeys::RightMouseButton)) {
        bReloading = true;
        GetWorldTimerManager().SetTimer(
            AmmoTimerHandle,
            this,
            &AMousePlayerController::Reload,
            ReloadSpeed,
            false
        );
    }
}

void AMousePlayerController::Reload() {
    Ammo = MaxAmmo;
    bReloading = false;
}

float AMousePlayerController::GetReloadProgress() const {
    if (!bReloading) return 0.0f;
    const FTimerManager& TimerManager = GetWorldTimerManager();
    const float Duration = TimerManager.GetTimerRate(AmmoTimerHandle);
    if (Duration <= 0.0f) return 0.0f;
    return FMath::Clamp(TimerManager.GetTimerElapsed(AmmoTimerHandle) / Duration, 0.0f, 1.0f);
}

