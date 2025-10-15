// Copyright Epic Games, Inc. All Rights Reserved.

#include "PuzzleGameGameMode.h"
#include "PuzzleGamePlayerController.h"
#include "PuzzleGamePawn.h"

APuzzleGameGameMode::APuzzleGameGameMode()
{
	// no pawn by default
	DefaultPawnClass = APuzzleGamePawn::StaticClass();
	// use our own player controller class
	PlayerControllerClass = APuzzleGamePlayerController::StaticClass();
}
