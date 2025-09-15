#pragma once

#include "CoreMinimal.h"
#include "ObstaculoPiso.h"
#include "PisoLento.generated.h"

UCLASS()
class BOYADVENTURE_USFX_API APisoLento : public AObstaculoPiso
{
	GENERATED_BODY()

public:
	APisoLento();

protected:
	// Detecta si un actor entra en la colisión
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	// Función para "congelar" al jugador
	void Congelar(AActor* Jugador);

	// Restaurar velocidad después de 5 segundos
	void RestaurarVelocidad(ACharacter* Jugador);
};
