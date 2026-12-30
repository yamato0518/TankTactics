// Fill out your copyright notice in the Description page of Project Settings.


#include "TankPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/GameplayStatics.h"

ATankPlayerController::ATankPlayerController()
{
	bShowMouseCursor = true;
}

void ATankPlayerController::BeginPlay()
{
	Super::BeginPlay();


	bShowMouseCursor		= true;
	bEnableClickEvents		= true;
	bEnableMouseOverEvents	= true;

	GridManager = Cast<AGridManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AGridManager::StaticClass()));
	if(!GridManager)
	{
		UE_LOG(LogTemp, Warning, TEXT("GridManager not found!"));
	}

	ULocalPlayer* LocalPlayer = GetLocalPlayer();

	if (LocalPlayer)
	{
		UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
		if (Subsystem)
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("DefaultMappingContext is null"));
			}
		}
	}
}

void ATankPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent);
	if (EnhancedInput)
	{
		if (ClickAction)
		{
			EnhancedInput->BindAction(ClickAction, ETriggerEvent::Started, this, &ATankPlayerController::OnMouseClick);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("ClickAction is NULL"));
		}
	}
}

void ATankPlayerController::OnMouseClick()
{
	FVector MouseWorldLocation;
	FVector MouseWorldDirection;
	if (DeprojectMousePositionToWorld(MouseWorldLocation, MouseWorldDirection))
	{
		if (GridManager)
		{
			FVector EndLocation = MouseWorldDirection * 10000.0f + MouseWorldLocation;
			FVector PlanePoint(0.0f, 0.0f, GridManager->GetActorLocation().Z);
			FVector PlaneNormal(0.0f, 0.0f, 1.0f);
			FVector HitLocation = FMath::LinePlaneIntersection(MouseWorldLocation, EndLocation, PlanePoint, PlaneNormal);

			UE_LOG(LogTemp, Warning, TEXT("Mouse Clicked at World Location: %s"), *HitLocation.ToString());

			int32 Row = -1;
			int32 Col = -1;
			if (GridManager->WorldToGrid(HitLocation, Row, Col))
			{
				GridManager->HighlightCell(Row, Col);
				UE_LOG(LogTemp, Warning, TEXT("Grid Position: Row=%d, Col=%d"), Row, Col);
			}
		}
	}
}

