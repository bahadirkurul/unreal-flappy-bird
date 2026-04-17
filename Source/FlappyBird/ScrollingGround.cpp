// Fill out your copyright notice in the Description page of Project Settings.


#include "ScrollingGround.h"

#include "FlappyBirdGameModeBase.h"
#include "PaperSpriteComponent.h"
#include "Kismet/GameplayStatics.h"

AScrollingGround::AScrollingGround()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}

void AScrollingGround::BeginPlay()
{
	Super::BeginPlay();

	float TotalWidth = TileWidth * TileCount;

	for (int32 i = 0; i < TileCount; i++)
	{
		FName TileName = *FString::Printf(TEXT("GroundTile_%d"), i);
		UPaperSpriteComponent* Tile = NewObject<UPaperSpriteComponent>(this, TileName);
		Tile->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
		Tile->RegisterComponent();

		if (GroundSprite)
		{
			Tile->SetSprite(GroundSprite);
		}

		Tile->SetRelativeLocation(FVector(-LeftExtent + TileWidth * i, 0.f, 0.f));
		Tile->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		Tile->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
		Tile->SetGenerateOverlapEvents(true);

		Tiles.Add(Tile);
	}
}

void AScrollingGround::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (Tiles.Num() == 0) return;

	AFlappyBirdGameModeBase* GameMode = Cast<AFlappyBirdGameModeBase>(
		UGameplayStatics::GetGameMode(GetWorld())
	);
	if (GameMode && GameMode->IsGameOver()) return;

	ScrollOffset -= ScrollSpeed * DeltaTime;

	// Wrap so ScrollOffset stays in [0, TileWidth) range
	float TotalWidth = TileWidth * TileCount;
	if (ScrollOffset <= -TileWidth)
	{
		ScrollOffset += TileWidth;
	}

	for (int32 i = 0; i < Tiles.Num(); i++)
	{
		if (!Tiles[i]) continue;
		float X = -LeftExtent + ScrollOffset + TileWidth * i;
		Tiles[i]->SetRelativeLocation(FVector(X, 0.f, 0.f));
	}
}

void AScrollingGround::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	for (UPaperSpriteComponent* Tile : Tiles)
	{
		if (Tile)
		{
			Tile->DestroyComponent();
		}
	}
	Tiles.Empty();

	Super::EndPlay(EndPlayReason);
}
