// Fill out your copyright notice in the Description page of Project Settings.


#include "Dado.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Engine/Engine.h"



// Sets default values
ADado::ADado()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//buscar la malla en los recursos del juego


	//cargala

	//asingar la malla a la instancia de la clase


	malla = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaDado"));
	RootComponent = malla;
	//malla->SetSimulatePhysics(true);

	//Persona p1("juan", "perez");

															//StaticMesh'/Game/Puzzle/Meshes/Dado.Dado'
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/Puzzle/Meshes/Dado.Dado"));
	if (MeshAsset.Succeeded())
	{
		malla->SetStaticMesh(MeshAsset.Object);
	}

}

// Called when the game starts or when spawned
void ADado::BeginPlay()
{
	Super::BeginPlay();

	//SetActorLocation()  -> asigna una posicion al objecto  utilizando la estructura FVector

	//GetActorLocation()  -> obtiene la poicion actual del objeto , te devuelve un FVEctor

	FVector newPosition(100, 100, 100);
	SetActorLocation(newPosition);
}

// Called every frame
void ADado::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//poner atributo visible y configurable  -> salto
	// topeMaximo
	// tomeMinimo 



	// Ahora se usan los atributos configurables salto, topeMaximo y topeMinimo
	float dx = salto; 
	FVector currentPosition = GetActorLocation();
	if (currentPosition.Z < topeMaximo) 
	{
		FVector newPosition(currentPosition.X, currentPosition.Y, currentPosition.Z + dx);
		SetActorLocation(newPosition);
	}

}

