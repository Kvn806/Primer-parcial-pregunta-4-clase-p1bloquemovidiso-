// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Enemigo.generated.h"

UCLASS()
class BOYADVENTURE_USFX_API AEnemigo : public ACharacter
{
	GENERATED_BODY()

public:
	// Constructor
	AEnemigo();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;


	// Métodos comunes
	virtual void Patrullar();
	virtual void Atacar();

protected:
	// Mesh del enemigo
	UPROPERTY(VisibleAnywhere, Category = "Enemigo")
	UStaticMeshComponent* EnemigoMesh;

	// Rango de detección del jugador
	UPROPERTY(EditAnywhere, Category = "IA")
	float RangoDeteccion = 600.0f;

	// Velocidad base
	UPROPERTY(EditAnywhere, Category = "IA")
	float VelocidadMovimiento = 200.0f;

	// Objetivo (jugador)
	AActor* Objetivo;

	// Dirección de patrulla (simple ida y vuelta en eje X)
	bool bMoviendoAdelante = true;

	// Límite de patrulla
	UPROPERTY(EditAnywhere, Category = "IA")
	float DistanciaPatrulla = 300.0f;

	// Posición inicial
	FVector PosicionInicial;
};
