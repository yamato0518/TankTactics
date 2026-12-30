// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "GridSearch.h"

#include <vector>

#include "GridManager.generated.h"

UCLASS()
class TANKTACTICS_API AGridManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGridManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(EditAnywhere, Category = "Grid")
	float CellSize = 100; //1マスの大きさ

	UPROPERTY(EditAnywhere, Category = "Grid")
	int32 GridRows = 10; //行数

	UPROPERTY(EditAnywhere, Category = "Grid")
	int32 GridColumns = 10; //列数

	std::vector<std::vector<bool>> BlockedCells; //移動不可マスの情報
	std::vector<GridPos> ReachableCells; //移動可能マスの情報

	void DrawGrid(); //Gridの描画
	void ShowReachableCells(); //移動可能マスの描画
	void DrawReachableCells(); //移動可能マスの描画

	void TestWorldToGrid(); //World座標からGrid座標への変換テスト
public:
	FVector GridToWorld(int32 Row, int32 Col) const; //Gridをワールド座標に変換
	bool WorldToGrid(const FVector& World, int32& OutRow, int32& OutCol) const; //ワールド座標をGridに変換
	void HighlightCell(int32 Row, int32 Col);	//指定したマスをハイライト表示
	void SetReachableCells(const std::vector<GridPos>& Cells); //移動可能マスの設定
	std::vector<GridPos> GetReachableCells(const GridPos& Start, int32 Movepoint) const; //移動可能マスの取得
	void ClearReachableCells(); //移動可能マスのクリア
};
