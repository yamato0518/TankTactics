// Fill out your copyright notice in the Description page of Project Settings.


#include "TankUnit.h"

#include "GridManager.h"

#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

// Sets default values
ATankUnit::ATankUnit()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TankBody"));
	Mesh->SetupAttachment(Root);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(TEXT("/Engine/BasicShapes/Cube"));
	if (CubeAsset.Succeeded())
	{
		Mesh->SetStaticMesh(CubeAsset.Object);
	}
}

// Called when the game starts or when spawned
void ATankUnit::BeginPlay()
{
	Super::BeginPlay();
	
	if (GridRef)
	{
		SetActorLocation(GridRef->GridToWorld(Row, Col));
	}
	Mesh->SetRelativeLocation(FVector(0.0f, 0.0f, 50.0f));
	SetActorScale3D(FVector(0.8f, 0.8f, 0.8f));
}

// Called every frame
void ATankUnit::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATankUnit::SetGridPosition(int32 NewRow, int32 NewCol)
{
	Row = NewRow;
	Col = NewCol;
}

