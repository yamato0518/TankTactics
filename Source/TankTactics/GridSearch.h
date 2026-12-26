// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include <vector>


struct GridPos
{
	int32 Row;
	int32 Col;
};

/**
 * 
 */
class TANKTACTICS_API GridSearch
{
public:
	GridSearch();
	~GridSearch();

	static std::vector<GridPos> CalcReachable(int32 Rows, int32 Cols, const std::vector<std::vector<bool>>& Blocked, const GridPos& Start, int32 MovePoint);
};
