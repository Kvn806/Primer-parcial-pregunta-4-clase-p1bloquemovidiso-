// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "p3_Bloque.generated.h"

UCLASS()
class BOYADVENTURE_USFX_API Ap3_Bloque : public AActor
{
	GENERATED_BODY()

public:
	Ap3_Bloque();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// Malla del bloque
	UPROPERTY(VisibleAnywhere, Category = "Bloque")
	UStaticMeshComponent* BloqueMesh;

	// Método para iniciar el movimiento al centro
	UFUNCTION()
	void Moverse();

private:
	// Posición objetivo (centro del nivel)
	FVector TargetLocation;

	// Velocidad promedio de movimiento
	UPROPERTY(EditAnywhere, Category = "Movimiento")
	float MoveSpeed;

	// Si está en movimiento o no
	bool bIsMoving;
};
