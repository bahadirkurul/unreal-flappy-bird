// Fill out your copyright notice in the Description page of Project Settings.


#include "FlappyPipeSpawner.h"

#include "FlappyBirdGameModeBase.h"
#include "FlappyPipe.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AFlappyPipeSpawner::AFlappyPipeSpawner()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AFlappyPipeSpawner::BeginPlay()
{
	Super::BeginPlay();
}

void AFlappyPipeSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bSpawningStarted) return;

	AFlappyBirdGameModeBase* GameMode = Cast<AFlappyBirdGameModeBase>(
		UGameplayStatics::GetGameMode(GetWorld())
	);
	if (!GameMode || GameMode->IsStarted())
	{
		StartSpawning();
	}
}

void AFlappyPipeSpawner::StartSpawning()
{
	bSpawningStarted = true;
	SetActorTickEnabled(false);

	GetWorldTimerManager().SetTimer(
		SpawnTimer,
		this,
		&AFlappyPipeSpawner::SpawnNext,
		FMath::Max(FirstSpawnDelay, KINDA_SMALL_NUMBER),
		false
	);
}

void AFlappyPipeSpawner::SpawnNext()
{
	AFlappyBirdGameModeBase* GameMode = Cast<AFlappyBirdGameModeBase>(
		UGameplayStatics::GetGameMode(GetWorld())
	);
	if (GameMode && GameMode->IsGameOver()) return;

	if (!PipeClass)
	{
		UE_LOG(LogTemp, Error, TEXT("PipeSpawner: PipeClass is not set! Assign a Blueprint subclass of FlappyPipe."));
		return;
	}

	const int32 Count = (FMath::FRand() < ComboChance) ? FMath::Max(1, PipesPerCombo) : 1;
	const FVector BaseLocation = GetActorLocation();
	// Shared gap so combo pipes line up into a single tunnel — otherwise touching
	// pipes with independent gaps form an unnavigable wall.
	const float SharedGapZ = FMath::FRandRange(MinGapZ, MaxGapZ);
	const float StepDirection = (Count > 1) ? (FMath::FRand() < 0.5f ? -1.f : 1.f) : 0.f;

	for (int32 i = 0; i < Count; ++i)
	{
		FVector SpawnLocation = BaseLocation;
		SpawnLocation.X += i * IntraComboSpacing;
		SpawnLocation.Z = SharedGapZ + i * ComboStepHeight * StepDirection;

		GetWorld()->SpawnActor<AFlappyPipe>(PipeClass, SpawnLocation, FRotator::ZeroRotator);
	}

	const float Speed = GetPipeMoveSpeed();
	if (Speed > KINDA_SMALL_NUMBER)
	{
		const float TailDistance = (Count - 1) * IntraComboSpacing;
		const float Delay = (TailDistance + PipeSpacing) / Speed;
		GetWorldTimerManager().SetTimer(
			SpawnTimer,
			this,
			&AFlappyPipeSpawner::SpawnNext,
			Delay,
			false
		);
	}
}

float AFlappyPipeSpawner::GetPipeMoveSpeed() const
{
	if (PipeClass)
	{
		if (const AFlappyPipe* CDO = PipeClass->GetDefaultObject<AFlappyPipe>())
		{
			return CDO->GetMoveSpeed();
		}
	}
	return 300.f;
}
