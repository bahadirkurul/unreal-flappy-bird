// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FlappyPipeSpawner.generated.h"

UCLASS()
class FLAPPYBIRD_API AFlappyPipeSpawner : public AActor
{
	GENERATED_BODY()

public:
	AFlappyPipeSpawner();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(EditAnywhere, Category = "Spawner")
	TSubclassOf<class AFlappyPipe> PipeClass;

	// Number of pipes spawned when a combo event fires.
	UPROPERTY(EditAnywhere, Category = "Spawner|Combo", meta = (ClampMin = "1"))
	int32 PipesPerCombo = 3;

	// Per-spawn chance of producing a combo instead of a single pipe (0 = never, 1 = always).
	UPROPERTY(EditAnywhere, Category = "Spawner|Combo", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float ComboChance = 0.15f;

	// Center-to-center distance between adjacent pipes inside a combo (world units).
	// Set this to the pipe sprite's width so combo pipes touch with no visible gap.
	UPROPERTY(EditAnywhere, Category = "Spawner|Combo", meta = (ClampMin = "0.0"))
	float IntraComboSpacing = 55.f;

	// Per-pipe vertical step applied across a combo so the gap climbs or descends
	// like a ladder. Each successive pipe is offset by this much from the previous.
	UPROPERTY(EditAnywhere, Category = "Spawner|Combo", meta = (ClampMin = "0.0"))
	float ComboStepHeight = 10.f;

	// Horizontal distance from the last pipe of one spawn event to the first pipe of the next.
	UPROPERTY(EditAnywhere, Category = "Spawner", meta = (ClampMin = "1.0"))
	float PipeSpacing = 290.f;

	// Gap center Z range (world). One Z is picked uniformly per spawn event and shared
	// across all pipes in that event, so combo pipes form a single aligned tunnel.
	UPROPERTY(EditAnywhere, Category = "Spawner")
	float MinGapZ = -100.f;

	UPROPERTY(EditAnywhere, Category = "Spawner")
	float MaxGapZ = 100.f;

	// Delay from game start before the first spawn event (seconds).
	UPROPERTY(EditAnywhere, Category = "Spawner", meta = (ClampMin = "0.0"))
	float FirstSpawnDelay = 0.25f;

	FTimerHandle SpawnTimer;
	bool bSpawningStarted = false;

	void StartSpawning();
	void SpawnNext();
	float GetPipeMoveSpeed() const;
};
