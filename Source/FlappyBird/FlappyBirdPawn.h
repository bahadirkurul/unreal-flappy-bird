// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "FlappyBirdPawn.generated.h"

struct FInputActionValue;

UCLASS()
class FLAPPYBIRD_API AFlappyBirdPawn : public APawn
{
	GENERATED_BODY()

public:
	AFlappyBirdPawn();
	virtual void Tick(float DeltaTime) override;
	virtual void BeginPlay() override;

protected:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	UPROPERTY(VisibleAnywhere)
	class UPaperSpriteComponent* BirdSprite;

	UPROPERTY(VisibleAnywhere)
	class USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere)
	class UCameraComponent* FollowCamera;

	// Enhanced Input
	UPROPERTY(EditDefaultsOnly, Category = "Bird|Input")
	class UInputMappingContext* FlapMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Bird|Input")
	class UInputAction* FlapAction;

	UPROPERTY(EditAnywhere, Category = "Bird|Physics")
	float Gravity = 1000.f;

	UPROPERTY(EditAnywhere, Category = "Bird|Physics")
	float FlapStrength = 350.f;

	// Z level the bird lands on after dying (world space)
	UPROPERTY(EditAnywhere, Category = "Bird|Physics")
	float GroundZ = -222.f;

	float VerticalVelocity = 0.f;
	bool bIsDead = false;

	// Sound effects
	UPROPERTY(EditDefaultsOnly, Category = "Bird|Audio")
	USoundBase* JumpSound;

	UPROPERTY(EditDefaultsOnly, Category = "Bird|Audio")
	USoundBase* DieSound;

	// Sprites swapped based on vertical velocity (rising / level / falling).
	UPROPERTY(EditDefaultsOnly, Category = "Bird|Sprites")
	class UPaperSprite* UpSprite = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "Bird|Sprites")
	class UPaperSprite* LevelSprite = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "Bird|Sprites")
	class UPaperSprite* DownSprite = nullptr;

	// Velocity (Z, uu/s) above which the bird is considered rising; below -threshold, falling.
	// Between -threshold and +threshold the level sprite is used.
	UPROPERTY(EditAnywhere, Category = "Bird|Sprites", meta = (ClampMin = "0.0"))
	float LevelVelocityThreshold = 80.f;

	// Wing-flap frames played in order on each tap. Override Up/Level/Down briefly so
	// the bird visibly flaps its wings when the player flaps. Leave empty to disable.
	UPROPERTY(EditDefaultsOnly, Category = "Bird|Sprites")
	TArray<class UPaperSprite*> FlapSprites;

	// Total seconds the flap animation plays after a tap. Frames are spread evenly.
	UPROPERTY(EditAnywhere, Category = "Bird|Sprites", meta = (ClampMin = "0.0"))
	float FlapAnimationDuration = 0.25f;

	float FlapAnimationRemaining = 0.f;

	void Flap(const FInputActionValue& Value);
	void ApplyGravity(float DeltaTime);
	void UpdateSprite(float DeltaTime);

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
				   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
				   bool bFromSweep, const FHitResult& SweepResult);
};
