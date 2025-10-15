// Copyright Epic Games, Inc. All Rights Reserved.

#include "PuzzleGameBlock.h"
#include "PuzzleGameBlockGrid.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstance.h"
#include "Kismet/KismetMathLibrary.h" //________

APuzzleGameBlock::APuzzleGameBlock()
{
	// Structure to hold one-time initialization
	struct FConstructorStatics
	{
		ConstructorHelpers::FObjectFinderOptional<UStaticMesh> PlaneMesh;
		ConstructorHelpers::FObjectFinderOptional<UMaterial> BaseMaterial;
		ConstructorHelpers::FObjectFinderOptional<UMaterialInstance> BlueMaterial;
		ConstructorHelpers::FObjectFinderOptional<UMaterialInstance> OrangeMaterial;
		FConstructorStatics()
			: PlaneMesh(TEXT("/Game/Puzzle/Meshes/PuzzleCube.PuzzleCube"))
			, BaseMaterial(TEXT("/Game/Puzzle/Meshes/BaseMaterial.BaseMaterial"))
			, BlueMaterial(TEXT("/Game/Puzzle/Meshes/BlueMaterial.BlueMaterial"))
			, OrangeMaterial(TEXT("/Game/Puzzle/Meshes/OrangeMaterial.OrangeMaterial"))
		{
		}
	};
	static FConstructorStatics ConstructorStatics;

	// Create dummy root scene component
	DummyRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Dummy0"));
	RootComponent = DummyRoot;

	// Create static mesh component
	BlockMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BlockMesh0"));
	BlockMesh->SetStaticMesh(ConstructorStatics.PlaneMesh.Get());
	BlockMesh->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.125f)); 
	BlockMesh->SetRelativeLocation(FVector(0.f,0.f,25.f));
	BlockMesh->SetMaterial(0, ConstructorStatics.BlueMaterial.Get());
	BlockMesh->SetupAttachment(DummyRoot);
	BlockMesh->OnClicked.AddDynamic(this, &APuzzleGameBlock::BlockClicked);
	BlockMesh->OnInputTouchBegin.AddDynamic(this, &APuzzleGameBlock::OnFingerPressedBlock);

	// Save a pointer to the orange material
	BaseMaterial = ConstructorStatics.BaseMaterial.Get();
	BlueMaterial = ConstructorStatics.BlueMaterial.Get();
	OrangeMaterial = ConstructorStatics.OrangeMaterial.Get();

	//________-
	// Asignar la malla del dado
	static ConstructorHelpers::FObjectFinder<UStaticMesh> DadoMesh(TEXT("/Game/Puzzle/Meshes/CUBE.CUBE"));
	if (DadoMesh.Succeeded())
	{
		BlockMesh->SetStaticMesh(DadoMesh.Object);
	}
	//________-
	static ConstructorHelpers::FObjectFinder<UMaterialInstance> RedMaterial(TEXT("/Game/Puzzle/Meshes/RedMaterial.RedMaterial"));
	if (RedMaterial.Succeeded())
	{
		BlockMesh->SetMaterial(0, RedMaterial.Object);
	}
	//_________-
	BlockMesh->SetSimulatePhysics(true); 
	BlockMesh->BodyInstance.bLockXRotation = false;
	BlockMesh->BodyInstance.bLockYRotation = false;
	BlockMesh->BodyInstance.bLockZRotation = false;
}

void APuzzleGameBlock::BlockClicked(UPrimitiveComponent* ClickedComp, FKey ButtonClicked)
{
	HandleClicked();
}


void APuzzleGameBlock::OnFingerPressedBlock(ETouchIndex::Type FingerIndex, UPrimitiveComponent* TouchedComponent)
{
	HandleClicked();
}

int APuzzleGameBlock::Randomizar(int min, int max) 
{
	return FMath::RandRange(min, max - 1);
}

void APuzzleGameBlock::HandleClicked()
{
	// Al hacer clic, el dado salta y rota aleatoriamente mostrando una de sus 6 caras
	ThrowDice();
	int cara = RotateDiceRandomly();
	if (OwningGrid)
	{
		OwningGrid->AddScore(cara);
	}
}

void APuzzleGameBlock::Highlight(bool bOn)
{
	// Do not highlight if the block has already been activated.
	if (bIsActive)
	{
		return;
	}

	if (bOn)
	{
		BlockMesh->SetMaterial(0, BaseMaterial);
	}
	else
	{
		BlockMesh->SetMaterial(0, BlueMaterial);
	}
}

//________
int APuzzleGameBlock::RotateDiceRandomly()
{
	TArray<FRotator> DiceRotations;
	DiceRotations.Add(FRotator(0.f, 00.0f, 90.f));   //  1   1
	DiceRotations.Add(FRotator(0.f, 0.0f, 00.f));     //  2   2
	DiceRotations.Add(FRotator(270.f, 0, 0.0f));   //   3   3
	DiceRotations.Add(FRotator(90.f, 0, 0.0f));   //   4   4
	DiceRotations.Add(FRotator(0.f, 0.f, 180.f));   //   5   5
	DiceRotations.Add(FRotator(0.f, 0.f, 270.f));   //   6   6

	int32 RandomIndex = FMath::RandRange(0, DiceRotations.Num() - 1);
	FRotator SelectedRotation = DiceRotations[RandomIndex];

	SetActorRotation(SelectedRotation);
	return RandomIndex + 1;
}

void APuzzleGameBlock::ThrowDice()
{
	if (!BlockMesh || !BlockMesh->IsSimulatingPhysics())
		return;

	// Clear any previous velocity
	BlockMesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
	BlockMesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);

	// Baja aún más la fuerza de salto para evitar que desaparezcan
	float safeJumpForce = OwningGrid ? FMath::Clamp(OwningGrid->jumpForce, 200.f, 800.f) : 400.f;
	FVector UpwardImpulse = FVector(0.f, 0.f, safeJumpForce);
	BlockMesh->AddImpulse(UpwardImpulse, NAME_None, true);

	// Aplica torque bajo para tumbling
	FVector RandomTorque = FVector(
		FMath::RandRange(-50.f, 50.f),
		FMath::RandRange(-50.f, 50.f),
		FMath::RandRange(-50.f, 50.f)
	);
	BlockMesh->AddTorqueInDegrees(RandomTorque, NAME_None, true);
}
//________


