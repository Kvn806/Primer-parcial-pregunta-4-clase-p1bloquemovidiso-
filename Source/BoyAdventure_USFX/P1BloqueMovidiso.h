// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "P1BloqueMovidiso.generated.h"

UCLASS()
class BOYADVENTURE_USFX_API AP1BloqueMovidiso : public AActor
{
	GENERATED_BODY()

public:
	AP1BloqueMovidiso();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	// Mesh principal del bloque
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* BloqueMesh;

	// Dirección de movimiento (horizontal o vertical)
	FVector DireccionMovimiento;

	// Velocidad de movimiento
	UPROPERTY(EditAnywhere, Category = "Movimiento")
	float VelocidadMovimiento;
};
