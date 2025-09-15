// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoRapido.generated.h"

UCLASS()
class BOYADVENTURE_USFX_API AEnemigoRapido : public AEnemigo
{
	GENERATED_BODY()

public:
	// Constructor
	AEnemigoRapido();

	// Sobrescribe el método Atacar
	virtual void Atacar() override;

protected:
	// Factor de rapidez extra al atacar
	UPROPERTY(EditAnywhere, Category = "IA Rapido")
	float FactorRapidez = 2.0f; // 2x más rápido que un enemigo normal
};
