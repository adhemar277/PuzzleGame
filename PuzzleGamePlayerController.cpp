// Copyright Epic Games, Inc. All Rights Reserved.

#include "PuzzleGamePlayerController.h"

APuzzleGamePlayerController::APuzzleGamePlayerController()
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableTouchEvents = true;
	DefaultMouseCursor = EMouseCursor::Crosshairs;
}
