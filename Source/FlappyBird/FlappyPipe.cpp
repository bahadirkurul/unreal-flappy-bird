// Fill out your copyright notice in the Description page of Project Settings.


#include "FlappyPipe.h"

#include "FlappyBirdGameModeBase.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "FlappyBirdPawn.h"
#include "PaperSpriteComponent.h"
#include "Kismet/GameplayStatics.h"

AFlappyPipe::AFlappyPipe()
{
    PrimaryActorTick.bCanEverTick = true;

    // Root
    USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    RootComponent = Root;

    // Üst boru
    UpperPipe = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("UpperPipe"));
    UpperPipe->SetupAttachment(RootComponent);
    UpperPipe->SetRelativeLocation(FVector(0.f, 0.f, GapSize / 2 + 300.f));
    UpperPipe->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    UpperPipe->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    UpperPipe->SetGenerateOverlapEvents(true);

    // Alt boru
    LowerPipe = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("LowerPipe"));
    LowerPipe->SetupAttachment(RootComponent);
    LowerPipe->SetRelativeLocation(FVector(0.f, 0.f, -(GapSize / 2 + 300.f)));
    LowerPipe->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    LowerPipe->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    LowerPipe->SetGenerateOverlapEvents(true);

    // Score trigger — boruların arasına
    ScoreTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("ScoreTrigger"));
    ScoreTrigger->SetupAttachment(RootComponent);
    ScoreTrigger->SetBoxExtent(FVector(10.f, 50.f, GapSize / 2));
    ScoreTrigger->SetCollisionProfileName(TEXT("Trigger"));

    ScoreTrigger->OnComponentBeginOverlap.AddDynamic(
        this, &AFlappyPipe::OnTriggerOverlap
    );
}

void AFlappyPipe::BeginPlay()
{
    Super::BeginPlay();
}

void AFlappyPipe::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Stop moving if game is over
    AFlappyBirdGameModeBase* GameMode = Cast<AFlappyBirdGameModeBase>(
        UGameplayStatics::GetGameMode(GetWorld())
    );
    if (GameMode && (GameMode->IsGameOver() || !GameMode->IsStarted())) return;

    // Sola hareket
    FVector NewLocation = GetActorLocation();
    NewLocation.X -= MoveSpeed * DeltaTime;
    SetActorLocation(NewLocation);

    // Ekrandan çıktıysa sil
    if (NewLocation.X < DestroyAtX)
    {
        Destroy();
    }
}

void AFlappyPipe::OnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                                    bool bFromSweep, const FHitResult& SweepResult)
{
    // Sadece kuş geçtiyse ve daha önce sayılmadıysa
    if (bScored) return;
    if (!Cast<AFlappyBirdPawn>(OtherActor)) return;

    bScored = true;

    if (ScoreSound)
    {
        UGameplayStatics::PlaySound2D(this, ScoreSound);
    }

    AFlappyBirdGameModeBase* GameMode = Cast<AFlappyBirdGameModeBase>(
        UGameplayStatics::GetGameMode(GetWorld())
    );

    if (GameMode)
    {
        GameMode->AddScore(1);
    }
}