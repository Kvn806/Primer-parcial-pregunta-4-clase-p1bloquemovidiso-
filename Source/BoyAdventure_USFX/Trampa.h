#pragma once

#include "CoreMinimal.h"
#include "Obstaculo.h"
#include "Trampa.generated.h"

UCLASS()
class BOYADVENTURE_USFX_API ATrampa : public AObstaculo
{
	GENERATED_BODY()

public:
	ATrampa();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(EditAnywhere, Category = "Movimiento")
	float VelocidadY = 200.0f;

	UPROPERTY(EditAnywhere, Category = "Movimiento")
	float DistanciaMaxima = 300.0f;

	float PosicionInicialY;
	int Direccion = 1;
};
