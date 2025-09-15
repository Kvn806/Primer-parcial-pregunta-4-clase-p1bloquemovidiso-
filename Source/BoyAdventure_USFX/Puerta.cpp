// Fill out your copyright notice in the Description page of Project Settings.

#include "Puerta.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInterface.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Kismet/KismetMathLibrary.h" // opcional para aleatoriedad

APuerta::APuerta()
{
	PrimaryActorTick.bCanEverTick = true;

	// Mesh
	PuertaMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PuertaMesh"));
	RootComponent = PuertaMesh;

	// Intento de asignar la malla (si la ruta existe)
	static ConstructorHelpers::FObjectFinder<UStaticMesh> PuertaMeshAsset(TEXT("StaticMesh'/Game/ThirdPerson/Meshes/Ramp_StaticMesh.Ramp_StaticMesh'"));
	if (PuertaMeshAsset.Succeeded())
	{
		PuertaMesh->SetStaticMesh(PuertaMeshAsset.Object);
	}
	// Material (si la ruta existe)
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> PuertaMaterial(TEXT("Material'/Game/StarterContent/Materials/M_Metal_Rust.M_Metal_Rust'"));
	if (PuertaMaterial.Succeeded())
	{
		PuertaMesh->SetMaterial(0, PuertaMaterial.Object);
	}

	// Collision box
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	CollisionBox->SetupAttachment(RootComponent);
	CollisionBox->SetBoxExtent(FVector(100.f, 100.f, 200.f));

	// IMPORTANT: bindear con la función que tiene la firma correcta
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &APuerta::OnOverlapBegin);

	bActiva = false;
	TiempoActivo = 0.0f;
}

void APuerta::BeginPlay()
{
	Super::BeginPlay();

	// Si quieres que empiecen activas puedes llamar Activarse() aquí o hacerlo desde GameMode.
	//Activarse();
}

void APuerta::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APuerta::Activarse()
{
	bActiva = true;
	// Tiempo aleatorio entero entre 1 y 10
	TiempoActivo = (float)FMath::RandRange(1, 10);
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(TimerHandleDesactivar, this, &APuerta::Desactivar, TiempoActivo, false);
	}
}

void APuerta::Desactivar()
{
	bActiva = false;
	// Si quieres que se reactiven automáticamente después de un tiempo, aquí podrías programarlo.
}

void APuerta::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	// Verificar estado activo
	if (!bActiva) return;
	if (!OtherActor || OtherActor == this) return;

	// Solo el personaje (ajusta si quieres otros actores)
	ACharacter* Player = Cast<ACharacter>(OtherActor);
	if (!Player) return;

	// Llamar a la función de teletransporte (puede ser sobrescrita)
	Teletransportar(OtherActor);
}

void APuerta::Teletransportar(AActor* Actor)
{
	if (!Actor) return;
	if (OtrasPuertas.Num() == 0) return;

	// Elegir aleatoriamente una de las otras puertas
	int32 Index = FMath::RandRange(0, OtrasPuertas.Num() - 1);
	APuerta* Destino = OtrasPuertas[Index];

	// Por si acaso, evitar teletransportar a sí misma
	if (!Destino || Destino == this)
	{
		// buscar otra válida
		for (APuerta* P : OtrasPuertas)
		{
			if (P && P != this)
			{
				Destino = P;
				break;
			}
		}
	}

	if (Destino)
	{
		// Mover el actor a la posición de la puerta destino (ajusta offset si hace falta)
		FVector NewLocation = Destino->GetActorLocation() + FVector(200.f, 0.f, 0.f);
		Actor->SetActorLocation(NewLocation);
	}
}
