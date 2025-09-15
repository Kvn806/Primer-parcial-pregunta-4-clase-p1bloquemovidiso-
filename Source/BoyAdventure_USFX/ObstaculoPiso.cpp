#include "ObstaculoPiso.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

AObstaculoPiso::AObstaculoPiso()
{
	// Cargar la malla de piso plano
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/Geometry/Meshes/TemplateFloor.TemplateFloor"));
	if (MeshAsset.Succeeded())
	{
		ObstaculoMesh->SetStaticMesh(MeshAsset.Object);
		ObstaculoMesh->SetRelativeScale3D(FVector(1.0f, 1.0f, 1.0f));
	}
}

void AObstaculoPiso::Activarse()
{
	UE_LOG(LogTemp, Warning, TEXT("Obstáculo Piso activado!"));
}
