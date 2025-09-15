// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemigoRapido.h"
#include "Kismet/GameplayStatics.h"

// Constructor
AEnemigoRapido::AEnemigoRapido()
{
	// Opcional: hacer que el mesh se vea distinto (escala más pequeña por ejemplo)
	if (EnemigoMesh)
	{
		EnemigoMesh->SetRelativeScale3D(FVector(1.0f)); // más pequeño que el enemigo normal
	}

	// Más rápido al caminar de base
	VelocidadMovimiento = 300.0f;
}

// Sobrescribe Atacar con rapidez extra
void AEnemigoRapido::Atacar()
{
	if (!Objetivo) return;

	// Movimiento hacia el jugador con velocidad extra
	FVector Direccion = (Objetivo->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	FVector NuevaPos = GetActorLocation() + Direccion * VelocidadMovimiento * FactorRapidez * GetWorld()->GetDeltaSeconds();

	SetActorLocation(NuevaPos);

	UE_LOG(LogTemp, Warning, TEXT("⚡ EnemigoRapido atacando velozmente al jugador!"));
}
