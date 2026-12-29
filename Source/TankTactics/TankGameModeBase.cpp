// Fill out your copyright notice in the Description page of Project Settings.


#include "TankGameModeBase.h"
#include "TankPlayerController.h"

ATankGameModeBase::ATankGameModeBase()
{
	PlayerControllerClass = ATankPlayerController::StaticClass();
}
