// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Dado.generated.h"

UCLASS()
class PUZZLEGAME_API ADado : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADado();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UStaticMeshComponent* malla;



protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movimiento")
	float salto = 1.0f; // ____________

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movimiento")
	float topeMaximo = 200.0f; // ____________

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movimiento")
	float topeMinimo = 100.0f; // ____________
};
