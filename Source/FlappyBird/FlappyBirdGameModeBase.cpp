// Fill out your copyright notice in the Description page of Project Settings.


#include "FlappyBirdGameModeBase.h"

#include "FlappyBirdPawn.h"
#include "FlappyPlayerController.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AFlappyBirdGameModeBase::AFlappyBirdGameModeBase()
{
	DefaultPawnClass = AFlappyBirdPawn::StaticClass();
	PlayerControllerClass = AFlappyPlayerController::StaticClass();
	
	Score = 0;
	bIsGameOver = false;
	bIsStarted = false;
}

void AFlappyBirdGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	// When restarting via RestartGame() we pass ?SkipStart=1 and go straight into gameplay
	if (UGameplayStatics::HasOption(OptionsString, TEXT("SkipStart")))
	{
		bIsStarted = true;
		ShowHUD();
	}
	else
	{
		ShowStartScreen();
	}
}

void AFlappyBirdGameModeBase::StartGame()
{
	if (bIsStarted || bIsGameOver) return;

	bIsStarted = true;

	if (StartScreenWidget)
	{
		StartScreenWidget->RemoveFromParent();
		StartScreenWidget = nullptr;
	}

	// Hand input back to gameplay so flap works
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		PC->bShowMouseCursor = false;
		PC->SetInputMode(FInputModeGameOnly());
	}

	ShowHUD();
}

void AFlappyBirdGameModeBase::AddScore(int32 Points)
{
	if (bIsGameOver) return;

	Score += Points;
	UE_LOG(LogTemp, Log, TEXT("Score: %d"), Score);

	// Blueprint event tetikle (HUD güncellemesi için)
	// OnScoreUpdated(); // aşağıda tanımlayacağız
}

void AFlappyBirdGameModeBase::GameOver()
{
	if (bIsGameOver) return;

	bIsGameOver = true;
	UE_LOG(LogTemp, Warning, TEXT("Game Over! Final Score: %d"), Score);

	ShowGameOverScreen();
}

void AFlappyBirdGameModeBase::RestartGame()
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
	UGameplayStatics::OpenLevel(
		this,
		FName(*GetWorld()->GetName()),
		false,
		TEXT("SkipStart=1")
	);
}

void AFlappyBirdGameModeBase::ShowGameOverScreen()
{
	if (GameOverWidgetClass)
	{
		GameOverWidget = CreateWidget<UUserWidget>(GetWorld(), GameOverWidgetClass);
		if (GameOverWidget)
		{
			GameOverWidget->AddToViewport(10);

			// Mouse cursor'ı göster ve UI input'u aç
			if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
			{
				PC->bShowMouseCursor = true;
				PC->SetInputMode(FInputModeUIOnly());
			}
		}
	}
}

void AFlappyBirdGameModeBase::ShowStartScreen()
{
	if (StartScreenWidgetClass)
	{
		StartScreenWidget = CreateWidget<UUserWidget>(GetWorld(), StartScreenWidgetClass);
		if (StartScreenWidget)
		{
			StartScreenWidget->AddToViewport();

			// Defer input-mode change: at GameMode::BeginPlay the PlayerController
			// isn't fully initialized, so setting it immediately doesn't stick.
			FTimerHandle Handle;
			GetWorldTimerManager().SetTimer(Handle, [this]()
			{
				if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
				{
					PC->bShowMouseCursor = true;
					FInputModeUIOnly Mode;
					if (StartScreenWidget)
					{
						Mode.SetWidgetToFocus(StartScreenWidget->TakeWidget());
					}
					PC->SetInputMode(Mode);
				}
			}, 0.1f, false);
		}
	}
}

void AFlappyBirdGameModeBase::ShowHUD()
{
	if (HUDWidgetClass)
	{
		HUDWidget = CreateWidget<UUserWidget>(
			GetWorld(),
			HUDWidgetClass
		);

		if (HUDWidget)
		{
			HUDWidget->AddToViewport();
		}
	}
}
