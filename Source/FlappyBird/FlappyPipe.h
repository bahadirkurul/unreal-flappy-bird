// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PaperSpriteComponent.h"
#include "GameFramework/Actor.h"
#include "FlappyPipe.generated.h"

UCLASS()
class FLAPPYBIRD_API AFlappyPipe : public AActor
{
	GENERATED_BODY()
	
public:
	AFlappyPipe();
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintPure, Category = "Pipe")
	float GetMoveSpeed() const { return MoveSpeed; }

protected:
	virtual void BeginPlay() override;

private:
	// Üst boru
	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = "true"))
	UPaperSpriteComponent* UpperPipe;

	// Alt boru
	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess = "true"))
	UPaperSpriteComponent* LowerPipe;

	// Puan trigger box — kuş buradan geçince skor artar
	UPROPERTY(VisibleAnywhere)
	class UBoxComponent* ScoreTrigger;

	// Borunun sola hareket hızı
	UPROPERTY(EditAnywhere, Category = "Pipe")
	float MoveSpeed = 300.f;

	// Üst ve alt boru arası boşluk
	UPROPERTY(EditAnywhere, Category = "Pipe")
	float GapSize = 150.f;

	// Borunun destroy olacağı X pozisyonu
	UPROPERTY(EditAnywhere, Category = "Pipe")
	float DestroyAtX = -1000.f;

	bool bScored = false;

	UPROPERTY(EditDefaultsOnly, Category = "Pipe|Audio")
	USoundBase* ScoreSound;

	UFUNCTION()
	void OnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
						  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
						  bool bFromSweep, const FHitResult& SweepResult);
};
