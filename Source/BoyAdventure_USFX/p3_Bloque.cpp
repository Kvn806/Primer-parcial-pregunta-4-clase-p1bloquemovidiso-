// Fill out your copyright notice in the Description page of Project Settings.

#include "p3_Bloque.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInterface.h"

// Sets default values
Ap3_Bloque::Ap3_Bloque()
{
	PrimaryActorTick.bCanEverTick = true;

	// Crear componente de malla
	BloqueMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BloqueMesh"));
	RootComponent = BloqueMesh;

	// Asignar la malla
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshObj(TEXT("StaticMesh'/Game/ThirdPerson/Meshes/Ramp_StaticMesh.Ramp_StaticMesh'"));
	if (MeshObj.Succeeded())
	{
		BloqueMesh->SetStaticMesh(MeshObj.Object);
	}

	// Asignar el material
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialObj(TEXT("Material'/Game/StarterContent/Materials/M_Tech_Hex_Tile_Pulse.M_Tech_Hex_Tile_Pulse'"));
	if (MaterialObj.Succeeded())
	{
		BloqueMesh->SetMaterial(0, MaterialObj.Object);
	}

	// Configuración inicial
	MoveSpeed = 10.0f; // Unidades por segundo
	bIsMoving = false;
	TargetLocation = FVector::ZeroVector;
}

void Ap3_Bloque::BeginPlay()
{
	Super::BeginPlay();
}

void Ap3_Bloque::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsMoving)
	{
		FVector CurrentLocation = GetActorLocation();

		// Movimiento suave hacia el centro
		FVector NewLocation = FMath::VInterpTo(CurrentLocation, TargetLocation, DeltaTime, MoveSpeed / 100.0f);
		SetActorLocation(NewLocation);

		// Si ya llegó cerca del centro, detener
		if (FVector::Dist(NewLocation, TargetLocation) < 10.0f)
		{
			bIsMoving = false;
		}
	}
}

void Ap3_Bloque::Moverse()
{
	// Definir el centro como posición objetivo
	TargetLocation = FVector(0.0f, 0.0f, 300.0f);
	bIsMoving = true;
}
