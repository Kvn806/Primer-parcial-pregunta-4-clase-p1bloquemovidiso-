#include "Obstaculo.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AObstaculo::AObstaculo()
{
	PrimaryActorTick.bCanEverTick = true;

	// Crear la malla base
	ObstaculoMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ObstaculoMesh"));
	RootComponent = ObstaculoMesh;

	// Cargar una malla por defecto
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube"));
	if (MeshAsset.Succeeded())
	{
		ObstaculoMesh->SetStaticMesh(MeshAsset.Object);
		// Lo escalamos para que parezca una plataforma
		ObstaculoMesh->SetRelativeScale3D(FVector(1.0f, 1.0f, 0.2f));
	}
}

void AObstaculo::BeginPlay()
{
	Super::BeginPlay();
}

void AObstaculo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Método genérico que se puede sobrescribir en clases hijas
void AObstaculo::Activarse()
{
	UE_LOG(LogTemp, Warning, TEXT("Obstaculo activado!"));
}
