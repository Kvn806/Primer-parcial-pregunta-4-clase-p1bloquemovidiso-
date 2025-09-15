#include "Trampa.h"

ATrampa::ATrampa()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ATrampa::BeginPlay()
{
	Super::BeginPlay();
	PosicionInicialY = GetActorLocation().Y;
}

void ATrampa::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector Posicion = GetActorLocation();
	Posicion.Y += VelocidadY * Direccion * DeltaTime;
	SetActorLocation(Posicion);

	if (FMath::Abs(Posicion.Y - PosicionInicialY) >= DistanciaMaxima)
	{
		Direccion *= -1;
	}
}
