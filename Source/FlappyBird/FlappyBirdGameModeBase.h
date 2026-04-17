// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FlappyBirdGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class FLAPPYBIRD_API AFlappyBirdGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AFlappyBirdGameModeBase();

	// Skor artırma
	UFUNCTION(BlueprintCallable, Category = "Game")
	void AddScore(int32 Points);

	// Game Over
	UFUNCTION(BlueprintCallable, Category = "Game")
	void GameOver();

	// Mevcut skoru döndür
	UFUNCTION(BlueprintPure, Category = "Game")
	int32 GetScore() const { return Score; }

	UFUNCTION(BlueprintPure, Category = "Game")
	bool IsGameOver() const { return bIsGameOver; }

	UFUNCTION(BlueprintPure, Category = "Game")
	bool IsStarted() const { return bIsStarted; }

	// First-flap transition from start screen to gameplay
	UFUNCTION(BlueprintCallable, Category = "Game")
	void StartGame();

	// Oyunu yeniden başlat
	UFUNCTION(BlueprintCallable, Category = "Game")
	void RestartGame();
	
	// UFUNCTION(BlueprintImplementableEvent, Category = "Game")
	// void OnScoreUpdated();
	//
	// UFUNCTION(BlueprintImplementableEvent, Category = "Game")
	// void OnGameOver();

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game")
	int32 Score;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game")
	bool bIsGameOver;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game")
	bool bIsStarted;

	// HUD sınıfı — Blueprint'ten atanabilir
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UUserWidget> HUDWidgetClass;

	UPROPERTY()
	class UUserWidget* HUDWidget;

	// Game Over widget
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UUserWidget> GameOverWidgetClass;

	UPROPERTY()
	class UUserWidget* GameOverWidget;

	// Start screen widget — shown before the first flap
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UUserWidget> StartScreenWidgetClass;

	UPROPERTY()
	class UUserWidget* StartScreenWidget;

private:
	void ShowHUD();
	void ShowGameOverScreen();
	void ShowStartScreen();
};
