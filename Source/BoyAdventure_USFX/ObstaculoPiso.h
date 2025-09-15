#pragma once

#include "CoreMinimal.h"
#include "Obstaculo.h"
#include "ObstaculoPiso.generated.h"

UCLASS()
class BOYADVENTURE_USFX_API AObstaculoPiso : public AObstaculo
{
	GENERATED_BODY()

public:
	AObstaculoPiso();

	// Sobrescribimos el método Activarse si lo necesitamos
	virtual void Activarse() override;
};
