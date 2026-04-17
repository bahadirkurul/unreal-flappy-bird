// Fill out your copyright notice in the Description page of Project Settings.


#include "FlappyBirdPawn.h"

#include "FlappyBirdGameModeBase.h"
#include "PaperSprite.h"
#include "PaperSpriteComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Kismet/GameplayStatics.h"

AFlappyBirdPawn::AFlappyBirdPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	// Bird Sprite — root component olarak kullan, collision sprite'dan gelecek
	BirdSprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("BirdSprite"));
	RootComponent = BirdSprite;

	BirdSprite->SetSimulatePhysics(false);
	BirdSprite->SetEnableGravity(false);
	BirdSprite->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BirdSprite->SetCollisionProfileName(TEXT("Pawn"));
	BirdSprite->SetMobility(EComponentMobility::Movable);
	BirdSprite->SetGenerateOverlapEvents(true);
	BirdSprite->OnComponentBeginOverlap.AddDynamic(this, &AFlappyBirdPawn::OnOverlap);

	// Camera boom — stays fixed in world space while pawn moves
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 500.f;
	CameraBoom->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	CameraBoom->bDoCollisionTest = false;
	CameraBoom->SetAbsolute(true, true, false);

	// Camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
}

void AFlappyBirdPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (FlapAction)
		{
			EnhancedInput->BindAction(FlapAction, ETriggerEvent::Started, this, &AFlappyBirdPawn::Flap);
		}
	}
}

void AFlappyBirdPawn::BeginPlay()
{
	Super::BeginPlay();

	// Force pawn Y (green axis) to 1 so it renders in front of pipes at Y=0
	FVector Loc = GetActorLocation();
	Loc.Y = 1.f;
	SetActorLocation(Loc);

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (FlapMappingContext)
			{
				Subsystem->AddMappingContext(FlapMappingContext, 0);
			}
		}
	}
}

void AFlappyBirdPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Hold position on the start screen until the player flaps
	AFlappyBirdGameModeBase* GameMode = Cast<AFlappyBirdGameModeBase>(GetWorld()->GetAuthGameMode());
	if (GameMode && !GameMode->IsStarted())
	{
		UpdateSprite(DeltaTime);
		return;
	}

	ApplyGravity(DeltaTime);
	UpdateSprite(DeltaTime);
}

void AFlappyBirdPawn::UpdateSprite(float DeltaTime)
{
	if (!BirdSprite) return;

	UPaperSprite* Target = nullptr;

	// Wing-flap animation takes priority over velocity-based pose so the tap reads visually.
	if (FlapAnimationRemaining > 0.f && FlapSprites.Num() > 0 && FlapAnimationDuration > KINDA_SMALL_NUMBER)
	{
		FlapAnimationRemaining = FMath::Max(0.f, FlapAnimationRemaining - DeltaTime);
		const float Elapsed = FlapAnimationDuration - FlapAnimationRemaining;
		const float Progress = FMath::Clamp(Elapsed / FlapAnimationDuration, 0.f, 0.9999f);
		const int32 Index = FMath::Clamp(FMath::FloorToInt(Progress * FlapSprites.Num()), 0, FlapSprites.Num() - 1);
		Target = FlapSprites[Index];
	}

	if (!Target)
	{
		Target = LevelSprite;
		if (VerticalVelocity > LevelVelocityThreshold)
		{
			Target = UpSprite ? UpSprite : LevelSprite;
		}
		else if (VerticalVelocity < -LevelVelocityThreshold)
		{
			Target = DownSprite ? DownSprite : LevelSprite;
		}
	}

	if (Target && BirdSprite->GetSprite() != Target)
	{
		BirdSprite->SetSprite(Target);
	}
}

void AFlappyBirdPawn::Flap(const FInputActionValue& Value)
{
	if (bIsDead) return;

	// Ignore flap input until the start screen hands off to gameplay
	AFlappyBirdGameModeBase* GameMode = Cast<AFlappyBirdGameModeBase>(GetWorld()->GetAuthGameMode());
	if (GameMode && !GameMode->IsStarted()) return;

	VerticalVelocity = FlapStrength;
	FlapAnimationRemaining = FlapAnimationDuration;

	if (JumpSound)
	{
		UGameplayStatics::PlaySound2D(this, JumpSound);
	}
}

void AFlappyBirdPawn::ApplyGravity(float DeltaTime)
{
	VerticalVelocity -= Gravity * DeltaTime;
	VerticalVelocity = FMath::Clamp(VerticalVelocity, -800.f, 800.f);

	FVector Delta = FVector(0.f, 0.f, VerticalVelocity * DeltaTime);
	AddActorWorldOffset(Delta, true);

	// Clamp to ground so the dead bird doesn't fall through the floor
	FVector CurrentLoc = GetActorLocation();
	if (CurrentLoc.Z <= GroundZ)
	{
		CurrentLoc.Z = GroundZ;
		SetActorLocation(CurrentLoc);
		VerticalVelocity = 0.f;
	}

	// Rotate bird based on vertical velocity: nose up when rising, nose down when falling
	float TargetAngle = FMath::GetMappedRangeValueClamped(
		FVector2D(-800.f, 800.f),
		FVector2D(-90.f, 45.f),
		VerticalVelocity
	);
	float CurrentAngle = GetActorRotation().Pitch;
	float NewAngle = FMath::FInterpTo(CurrentAngle, TargetAngle, DeltaTime, 8.f);
	SetActorRotation(FRotator(NewAngle, 0.f, 0.f));
}

void AFlappyBirdPawn::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
							 UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
							 bool bFromSweep, const FHitResult& SweepResult)
{
	if (bIsDead) return;

	// Sadece pipe sprite'larına çarptığında game over (ScoreTrigger'ı yoksay)
	if (!Cast<UPaperSpriteComponent>(OtherComp)) return;

	bIsDead = true;
	// Give a small upward bump so the death fall feels like the original Flappy Bird
	VerticalVelocity = FlapStrength * 0.5f;

	if (DieSound)
	{
		UGameplayStatics::PlaySound2D(this, DieSound);
	}

	// GameMode'a haber ver
	if (AFlappyBirdGameModeBase* GameMode = Cast<AFlappyBirdGameModeBase>(GetWorld()->GetAuthGameMode()))
	{
		GameMode->GameOver();
	}
}