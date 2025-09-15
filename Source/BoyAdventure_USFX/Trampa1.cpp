#include "Trampa1.h"

ATrampa1::ATrampa1()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ATrampa1::BeginPlay()
{
	Super::BeginPlay();
}

void ATrampa1::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Temporizador += DeltaTime;

	if (Temporizador >= TiempoCambio)
	{
		AlternarVisibilidad();
		Temporizador = 0.0f;
	}
}

void ATrampa1::AlternarVisibilidad()
{
	bVisible = !bVisible;
	ObstaculoMesh->SetVisibility(bVisible);
	ObstaculoMesh->SetCollisionEnabled(bVisible ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
}
