// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemigoAire.h"
#include "Kismet/GameplayStatics.h"

// Constructor
AEnemigoAire::AEnemigoAire()
{
	// Si quieres que el enemigo aéreo se vea distinto, escalar un poco el mesh
	if (EnemigoMesh)
	{
		EnemigoMesh->SetRelativeScale3D(FVector(1.2f, 1.2f, 2.0f)); // más alargado
	}

	// Velocidad de movimiento base un poco mayor
	VelocidadMovimiento = 250.0f;
}

// Sobrescribe Atacar con ataque aéreo
void AEnemigoAire::Atacar()
{
	if (!Objetivo) return;

	// Obtiene la posición del jugador
	FVector PosJugador = Objetivo->GetActorLocation();

	// Le sumamos altura para simular que ataca desde arriba
	PosJugador.Z += AlturaDeAtaque;

	// Movimiento hacia la posición aérea sobre el jugador
	FVector Direccion = (PosJugador - GetActorLocation()).GetSafeNormal();
	FVector NuevaPos = GetActorLocation() + Direccion * VelocidadMovimiento * GetWorld()->GetDeltaSeconds();

	SetActorLocation(NuevaPos);

	UE_LOG(LogTemp, Warning, TEXT("?? EnemigoAire atacando desde el cielo!"));
}
