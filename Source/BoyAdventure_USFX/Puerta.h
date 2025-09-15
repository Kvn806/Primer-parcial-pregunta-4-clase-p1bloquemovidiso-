// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Puerta.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class BOYADVENTURE_USFX_API APuerta : public AActor
{
	GENERATED_BODY()

public:
	APuerta();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// Activa la puerta por un tiempo aleatorio (1-10s)
	UFUNCTION(BlueprintCallable)
	void Activarse();

	// Teletransporta el actor (puede ser sobrescrito)
	virtual void Teletransportar(AActor* Actor);

	// Otras puertas a las que puede enviar
	UPROPERTY()
	TArray<APuerta*> OtrasPuertas;

protected:
	// Mesh de la puerta
	UPROPERTY(VisibleAnywhere, Category = "Puerta")
	UStaticMeshComponent* PuertaMesh;

	// Box para detección
	UPROPERTY(VisibleAnywhere, Category = "Puerta")
	UBoxComponent* CollisionBox;

	// Estado
	UPROPERTY(VisibleAnywhere, Category = "Puerta")
	bool bActiva;

	// Tiempo activo
	float TiempoActivo;

	FTimerHandle TimerHandleDesactivar;

	// Desactiva la puerta
	void Desactivar();

	// --- Handler compatible con AddDynamic: firma exacta requerida ---
	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);
};
