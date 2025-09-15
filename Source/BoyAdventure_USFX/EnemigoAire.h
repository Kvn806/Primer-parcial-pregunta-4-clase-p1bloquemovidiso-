// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoAire.generated.h"

UCLASS()
class BOYADVENTURE_USFX_API AEnemigoAire : public AEnemigo
{
	GENERATED_BODY()

public:
	// Constructor
	AEnemigoAire();

	// Sobrescribe el método Atacar
	virtual void Atacar() override;

protected:
	// Altura extra para el ataque aéreo
	UPROPERTY(EditAnywhere, Category = "IA Aérea")
	float AlturaDeAtaque = 300.0f;
};
