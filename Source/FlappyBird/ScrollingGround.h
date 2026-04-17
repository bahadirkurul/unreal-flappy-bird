// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ScrollingGround.generated.h"

UCLASS()
class FLAPPYBIRD_API AScrollingGround : public AActor
{
	GENERATED_BODY()

public:
	AScrollingGround();
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

private:
	// The sprite to use for each ground tile
	UPROPERTY(EditAnywhere, Category = "Ground")
	class UPaperSprite* GroundSprite;

	// Scroll speed — should match pipe move speed
	UPROPERTY(EditAnywhere, Category = "Ground")
	float ScrollSpeed = 300.f;

	// Width of one ground tile (set to match your sprite width in world units)
	UPROPERTY(EditAnywhere, Category = "Ground")
	float TileWidth = 335.f;

	// Number of tiles
	UPROPERTY(EditAnywhere, Category = "Ground", meta = (ClampMin = "2"))
	int32 TileCount = 10;

	// How far left tiles extend before wrapping (in world units)
	UPROPERTY(EditAnywhere, Category = "Ground")
	float LeftExtent = 600.f;

	UPROPERTY()
	TArray<class UPaperSpriteComponent*> Tiles;

	float ScrollOffset = 0.f;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
};
