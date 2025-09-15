#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Obstaculo.generated.h"

UCLASS()
class BOYADVENTURE_USFX_API AObstaculo : public AActor
{
	GENERATED_BODY()

public:
	// Constructor
	AObstaculo();

protected:
	// Se ejecuta al inicio
	virtual void BeginPlay() override;

public:
	// Se ejecuta cada frame
	virtual void Tick(float DeltaTime) override;

	// Método genérico que todos los obstáculos pueden sobreescribir
	virtual void Activarse();

protected:
	// Malla que usarán todas las trampas
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Obstaculo")
	UStaticMeshComponent* ObstaculoMesh;
};
