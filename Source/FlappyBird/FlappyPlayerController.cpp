// Fill out your copyright notice in the Description page of Project Settings.


#include "FlappyPlayerController.h"


void AFlappyPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Mouse cursor'ı gizle
	bShowMouseCursor = false;

	// Input'u aktif et
	SetInputMode(FInputModeGameOnly());
}
