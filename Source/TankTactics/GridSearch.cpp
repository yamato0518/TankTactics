// Fill out your copyright notice in the Description page of Project Settings.


#include "GridSearch.h"
#include <queue>

GridSearch::GridSearch()
{
}

GridSearch::~GridSearch()
{
}

//幅優先探索を用いて、移動可能なマスを計算する関数
std::vector<GridPos> GridSearch::CalcReachable(int32 Rows, int32 Cols, const std::vector<std::vector<bool>>& Blocked, const GridPos& Start, int32 MovePoint)
{
	std::queue<GridPos> Queue;
	std::vector<std::vector<int>> Distance(Rows, std::vector<int>(Cols, -1));

	const int32 Directions[4][2] = { {-1, 0}, { 1, 0},{0, -1}, { 0, 1} };
	Queue.push(Start);
	Distance[Start.Row][Start.Col] = 0;

	while (!Queue.empty())
	{
		GridPos Current = Queue.front();
		Queue.pop();
		
		if (Distance[Current.Row][Current.Col] >= MovePoint) continue;

		for (int32 i = 0; i < 4; i++)
		{
			int32 NewRow = Current.Row + Directions[i][0];
			int32 NewCol = Current.Col + Directions[i][1];

			if(NewRow < 0 || NewRow >=Rows || NewCol < 0 || NewCol >= Cols) continue;
			if (Distance[NewRow][NewCol] != -1) continue;
			if (Blocked[NewRow][NewCol]) continue;

			Distance[NewRow][NewCol] = Distance[Current.Row][Current.Col] + 1;
			Queue.push({ NewRow, NewCol });
		}
	}

	std::vector<GridPos> Reachable;
	for (int32 Row = 0; Row < Rows; Row++)
	{
		for (int32 Col = 0; Col < Cols; Col++)
		{
			if (Distance[Row][Col] != -1 && Distance[Row][Col] <= MovePoint)
			{
				Reachable.push_back({ Row, Col });
			}
		}
	}

	return Reachable;
}