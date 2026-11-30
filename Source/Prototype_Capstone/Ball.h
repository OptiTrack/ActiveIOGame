// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/SphereComponent.h"
#include "Shootable.h"
#include "Ball.generated.h"

UCLASS()
class PROTOTYPE_CAPSTONE_API ABall : public AActor, public IShootable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABall();

	/** Distinct targets hit since the ball was last shot. Drives the score multiplier. */
	UPROPERTY(VisibleAnywhere, Category = "Scoring")
	int HitCount = 0;

	/** False until the player shoots the ball. Kills before that get no combo multiplier. */
	UPROPERTY(VisibleAnywhere, Category = "Scoring")
	bool bHasBeenShot = false;

	/** Multiplier for the first target hit after the ball is shot. */
	UPROPERTY(EditAnywhere, Category = "Scoring")
	float FirstHitMultiplier = 1.2f;

	/** Added to the multiplier for each further target hit. */
	UPROPERTY(EditAnywhere, Category = "Scoring")
	float MultiplierStep = 0.2f;

	/** Highest multiplier a ball combo can reach. */
	UPROPERTY(EditAnywhere, Category = "Scoring")
	float MaxMultiplier = 2.0f;

	/** Score multiplier for a ball kill, based on HitCount. 1.0 if the ball was never shot. */
	float GetScoreMultiplier() const;

	/** Targets already counted toward the current combo, so each counts once per shot. */
	TSet<TWeakObjectPtr<AActor>> TargetsHitSinceShot;

	UPROPERTY(VisibleAnywhere, Category = "Physics")
	FVector Velocity = FVector(0.0f, 0.0f, 0.0f);

	UPROPERTY(VisibleAnywhere)
	USphereComponent* CollisionSphere;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* BallMesh;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	//virtual void NotifyActorOnClicked(FKey ButtonPressed) override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void OnShot_Implementation() override;

	UFUNCTION()
	void OnBallOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

};


