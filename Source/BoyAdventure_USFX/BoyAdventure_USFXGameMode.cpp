// Copyright Epic Games, Inc. All Rights Reserved.

#include "BoyAdventure_USFXGameMode.h"
#include "BoyAdventure_USFXCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"

// Clases del proyecto
#include "Trampa.h"
#include "Trampa1.h"
#include "EnemigoRapido.h"
#include "EnemigoAire.h"
#include "ObstaculoPiso.h"
#include "PisoLento.h"
#include "P1BloqueMovidiso.h"
#include "Puerta1.h"
#include "Puerta2.h"
#include "Puerta3.h"

ABoyAdventure_USFXGameMode::ABoyAdventure_USFXGameMode()
{
	// Asignar el personaje principal
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPersonCPP/Blueprints/ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}

void ABoyAdventure_USFXGameMode::BeginPlay()
{
	Super::BeginPlay();

	// Spawnear Trampa normal
	FVector SpawnLocation1(300.0f, 0.0f, 700.0f);
	GetWorld()->SpawnActor<ATrampa>(ATrampa::StaticClass(), SpawnLocation1, FRotator::ZeroRotator);

	// Spawnear Trampa que desaparece y aparece
	FVector SpawnLocation2(600.0f, 0.0f, 500.0f);
	GetWorld()->SpawnActor<ATrampa1>(ATrampa1::StaticClass(), SpawnLocation2, FRotator::ZeroRotator);

	// Spawnear Enemigo Rápido
	FVector SpawnLocation3(-1000.0f, 1000.0f, 100.0f);
	GetWorld()->SpawnActor<AEnemigoRapido>(AEnemigoRapido::StaticClass(), SpawnLocation3, FRotator::ZeroRotator);

	// Spawnear Enemigo Aéreo
	FVector SpawnLocation4(-1000.0f, -1000.0f, 200.0f);
	GetWorld()->SpawnActor<AEnemigoAire>(AEnemigoAire::StaticClass(), SpawnLocation4, FRotator::ZeroRotator);

	// Spawnear Obstáculo Piso
	FVector SpawnLocation5(0.0f, 500.0f, 100.0f);
	GetWorld()->SpawnActor<AObstaculoPiso>(AObstaculoPiso::StaticClass(), SpawnLocation5, FRotator::ZeroRotator);

	// Spawnear Piso Lento
	FVector SpawnLocation6(-1000.0f, -1000.0f, 200.0f);
	GetWorld()->SpawnActor<APisoLento>(APisoLento::StaticClass(), SpawnLocation6, FRotator::ZeroRotator);

	// =============================
	// Spawnear 4 bloques movidisos
	// =============================
	for (int i = 0; i < 4; i++)
	{
		FVector SpawnLocation(i * 400.0f, 0.0f, 300.0f); // Espaciados en X
		GetWorld()->SpawnActor<AP1BloqueMovidiso>(AP1BloqueMovidiso::StaticClass(), SpawnLocation, FRotator::ZeroRotator);
	}

	// =============================
	// Spawnear Puertas (1,2,3)
	// =============================
	APuerta1* P1 = GetWorld()->SpawnActor<APuerta1>(APuerta1::StaticClass(), FVector(900.f, 0.f, 300.f), FRotator::ZeroRotator);
	APuerta2* P2 = GetWorld()->SpawnActor<APuerta2>(APuerta2::StaticClass(), FVector(600.f, 500.f, 300.f), FRotator::ZeroRotator);
	APuerta3* P3 = GetWorld()->SpawnActor<APuerta3>(APuerta3::StaticClass(), FVector(300.f, -500.f, 300.f), FRotator::ZeroRotator);

	// Asignar referencias entre puertas
	if (P1 && P2 && P3)
	{
		P1->OtrasPuertas = { P2, P3 };
		P2->OtrasPuertas = { P1, P3 };
		P3->OtrasPuertas = { P1, P2 };
	}
}
