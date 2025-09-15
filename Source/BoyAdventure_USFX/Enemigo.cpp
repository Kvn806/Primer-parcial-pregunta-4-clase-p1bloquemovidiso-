// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemigo.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AEnemigo::AEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;

	// Crear y asignar el mesh
	EnemigoMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EnemigoMesh"));
	EnemigoMesh->SetupAttachment(RootComponent);

	// Cargar el mesh piramide
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_QuadPyramid.Shape_QuadPyramid'"));
	if (MeshAsset.Succeeded())
	{
		EnemigoMesh->SetStaticMesh(MeshAsset.Object);
		EnemigoMesh->SetRelativeScale3D(FVector(1.5f)); // escalar un poco si quieres
	}

	// Velocidad de movimiento base
	GetCharacterMovement()->MaxWalkSpeed = VelocidadMovimiento;
}

// Called when the game starts or when spawned
void AEnemigo::BeginPlay()
{
	Super::BeginPlay();

	// Guardar posición inicial para patrullaje
	PosicionInicial = GetActorLocation();

	// Buscar al jugador (Player 0)
	Objetivo = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
}

// Called every frame
void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (Objetivo)
	{
		float Distancia = FVector::Dist(GetActorLocation(), Objetivo->GetActorLocation());

		if (Distancia <= RangoDeteccion)
		{
			Atacar();
		}
		else
		{
			Patrullar();
		}
	}
}

// Patrullaje básico (moverse de un lado a otro en eje X)
void AEnemigo::Patrullar()
{
	FVector NuevaPos = GetActorLocation();

	if (bMoviendoAdelante)
	{
		NuevaPos.X += VelocidadMovimiento * GetWorld()->GetDeltaSeconds();
		if (NuevaPos.X >= PosicionInicial.X + DistanciaPatrulla)
		{
			bMoviendoAdelante = false;
		}
	}
	else
	{
		NuevaPos.X -= VelocidadMovimiento * GetWorld()->GetDeltaSeconds();
		if (NuevaPos.X <= PosicionInicial.X - DistanciaPatrulla)
		{
			bMoviendoAdelante = true;
		}
	}

	SetActorLocation(NuevaPos);
}

// Atacar (moverse hacia el jugador)
void AEnemigo::Atacar()
{
	if (!Objetivo) return;

	FVector Direccion = (Objetivo->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	FVector NuevaPos = GetActorLocation() + Direccion * VelocidadMovimiento * GetWorld()->GetDeltaSeconds();

	SetActorLocation(NuevaPos);

	UE_LOG(LogTemp, Warning, TEXT("Enemigo atacando al jugador!"));
}

// Called to bind functionality to input
void AEnemigo::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}
