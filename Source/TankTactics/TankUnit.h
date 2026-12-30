// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TankUnit.generated.h"

class AGridManager;
class UStaticMeshComponent;

UCLASS()
class TANKTACTICS_API ATankUnit : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATankUnit();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnywhere)
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* Mesh;


public:
	UPROPERTY(EditAnywhere)
	AGridManager* GridRef = nullptr;
	UPROPERTY(EditAnywhere)
	int32 Row = 0;
	UPROPERTY(EditAnywhere)
	int32 Col = 0;

	UPROPERTY(EditAnywhere)
	int32 MovePoint = 3;

	void SetGridPosition(int32 NewRow, int32 NewCol);
};
