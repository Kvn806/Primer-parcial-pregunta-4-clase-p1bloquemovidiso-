#pragma once

#include "CoreMinimal.h"
#include "Obstaculo.h"
#include "Trampa1.generated.h"

UCLASS()
class BOYADVENTURE_USFX_API ATrampa1 : public AObstaculo
{
	GENERATED_BODY()

public:
	ATrampa1();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(EditAnywhere, Category = "Trampa")
	float TiempoCambio = 1.5f;

	float Temporizador = 0.0f;
	bool bVisible = true;

	void AlternarVisibilidad();
};
