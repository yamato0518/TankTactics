// Fill out your copyright notice in the Description page of Project Settings.


#include "GridManager.h"

#include "DrawDebugHelpers.h"

// Sets default values
AGridManager::AGridManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AGridManager::BeginPlay()
{
	Super::BeginPlay();

	BlockedCells.assign(GridRows, std::vector<bool>(GridColumns, false));
	BlockedCells[0][1] = true;
	
	DrawGrid();
	
	SetReachableCells(GetReachableCells(GridPos{ 0, 0 }, 3));
}

// Called every frame
void AGridManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	DrawReachableCells();
}

void AGridManager::DrawGrid()
{
	FVector Extent(CellSize / 2.0f, CellSize / 2.0f, 1.0f);

	for (int32 Row = 0; Row < GridRows; Row++)
	{
		for (int32 Col = 0; Col < GridColumns; Col++)
		{
			DrawDebugBox(GetWorld(), GridToWorld(Row, Col), Extent, FColor::Green, true, -1.0f, 0, 3.0f);
		}
	}
}

void AGridManager::ShowReachableCells()
{
	std::vector<GridPos> Cells = GetReachableCells(GridPos{ 0, 0 }, 3);

	for (int i = 0; i < Cells.size(); i++)
	{
		const GridPos& Cell = Cells[i];
		FVector Extent(CellSize / 2.0f, CellSize / 2.0f, 1.0f);
		DrawDebugSolidBox(GetWorld(), GridToWorld(Cell.Row, Cell.Col), Extent, FColor::Blue, true, -1.0f, 0);
	}
}

void AGridManager::DrawReachableCells()
{
	for(int i = 0; i < ReachableCells.size(); i++)
	{
		const GridPos& Cell = ReachableCells[i];
		FVector Extent(CellSize / 2.0f, CellSize / 2.0f, 1.0f);
		DrawDebugSolidBox(GetWorld(), GridToWorld(Cell.Row, Cell.Col), Extent, FColor::Blue, false, 0.5f, 0);
	}
}

void AGridManager::TestWorldToGrid()
{
	bool bAllOk = true;

	for (int32 Row = 0; Row < GridRows; Row++)
	{
		for (int32 Col = 0; Col < GridColumns; Col++)
		{
			int32 OutRow = -1;
			int32 OutCol = -1;

			const FVector World = GridToWorld(Row, Col);
			const bool bFound = WorldToGrid(World, OutRow, OutCol);

			if (!bFound || OutRow != Row || OutCol != Col)
			{
				UE_LOG(LogTemp, Warning, TEXT("•sˆê’v: (%d, %d) -> (%d, %d) Œ©‚Â‚©‚Á‚½=%d"),
					Row, Col, OutRow, OutCol, bFound ? 1 : 0);
				bAllOk = false;
			}
		}
	}
	if (bAllOk)
	{
		UE_LOG(LogTemp, Log, TEXT("WorldToGrid test passed"));
	}
}

FVector AGridManager::GridToWorld(int32 Row, int32 Col) const
{
	const float Half = CellSize / 2.0f;
	return GetActorLocation() + FVector(Row * CellSize + Half, Col * CellSize + Half, 0.0f);
}

bool AGridManager::WorldToGrid(const FVector& World, int32& OutRow, int32& OutCol) const
{
	int32 Row = FMath::FloorToInt((World.X - GetActorLocation().X) / CellSize);
	int32 Col = FMath::FloorToInt((World.Y - GetActorLocation().Y) / CellSize);

	if(Row >= 0 && Row < GridRows && Col >= 0 && Col < GridColumns)
	{
		OutRow = Row;
		OutCol = Col;
		return true;
	}
	return false;
}

void AGridManager::HighlightCell(int32 Row, int32 Col)
{
	FVector Extent(CellSize / 2.0f, CellSize / 2.0f, 1.0f);
	DrawDebugSolidBox(GetWorld(), GridToWorld(Row, Col), Extent, FColor::Yellow, false, 1.0f, 0);
}

void AGridManager::SetReachableCells(const std::vector<GridPos>& Cells)
{
	ReachableCells = Cells;
}

std::vector<GridPos> AGridManager::GetReachableCells(const GridPos& Start, int32 Movepoint) const
{
	return GridSearch::CalcReachable(GridRows, GridColumns, BlockedCells, Start, Movepoint);
}

void AGridManager::ClearReachableCells()
{
	ReachableCells.clear();
}

