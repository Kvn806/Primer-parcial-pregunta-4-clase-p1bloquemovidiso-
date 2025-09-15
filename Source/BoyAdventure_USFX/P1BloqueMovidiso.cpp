#include "P1BloqueMovidiso.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInterface.h"

// Sets default values
AP1BloqueMovidiso::AP1BloqueMovidiso()
{
	PrimaryActorTick.bCanEverTick = true;

	// Crear el mesh
	BloqueMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BloqueMesh"));
	RootComponent = BloqueMesh;

	// Asignar la malla
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BloqueMeshAsset(TEXT("StaticMesh'/Game/Geometry/Meshes/1M_Cube.1M_Cube'"));
	if (BloqueMeshAsset.Succeeded())
	{
		BloqueMesh->SetStaticMesh(BloqueMeshAsset.Object);
	}

	// Asignar el material
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BloqueMaterial(TEXT("Material'/Game/StarterContent/Materials/M_Tech_Hex_Tile.M_Tech_Hex_Tile'"));
	if (BloqueMaterial.Succeeded())
	{
		BloqueMesh->SetMaterial(0, BloqueMaterial.Object);
	}

	// Velocidad por defecto
	VelocidadMovimiento = 200.0f;
}

// Called when the game starts or when spawned
void AP1BloqueMovidiso::BeginPlay()
{
	Super::BeginPlay();

	// Elegir aleatoriamente dirección horizontal o vertical
	if (FMath::RandBool())
	{
		DireccionMovimiento = FVector(1, 0, 0); // Horizontal (X)
	}
	else
	{
		DireccionMovimiento = FVector(0, 0, 1); // Vertical (Y)
	}
}

// Called every frame
void AP1BloqueMovidiso::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Mover el bloque
	FVector NuevaPosicion = GetActorLocation() + (DireccionMovimiento * VelocidadMovimiento * DeltaTime);
	SetActorLocation(NuevaPosicion);
}
