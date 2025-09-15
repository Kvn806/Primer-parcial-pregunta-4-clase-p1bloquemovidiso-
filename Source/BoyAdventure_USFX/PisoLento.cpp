#include "PisoLento.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

APisoLento::APisoLento()
{
	// Cargar material de agua
	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialAsset(TEXT("/Game/StarterContent/Materials/M_Water_Ocean.M_Water_Ocean"));
	if (MaterialAsset.Succeeded())
	{
		ObstaculoMesh->SetMaterial(0, MaterialAsset.Object);
	}

	// Activamos la colisión de overlap
	ObstaculoMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	ObstaculoMesh->SetGenerateOverlapEvents(true);

	// Vinculamos el evento de overlap
	ObstaculoMesh->OnComponentBeginOverlap.AddDynamic(this, &APisoLento::OnOverlapBegin);
}

void APisoLento::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		Congelar(OtherActor);
	}
}

void APisoLento::Congelar(AActor* Jugador)
{
	ACharacter* Character = Cast<ACharacter>(Jugador);
	if (Character)
	{
		// Reducimos la velocidad a 0 (congelado)
		Character->GetCharacterMovement()->MaxWalkSpeed = 0.0f;

		// Después de 5 segundos restauramos la velocidad
		FTimerHandle TimerHandle;
		GetWorldTimerManager().SetTimer(TimerHandle, [this, Character]()
			{
				RestaurarVelocidad(Character);
			}, 5.0f, false);

		UE_LOG(LogTemp, Warning, TEXT("Jugador congelado por 5 segundos en PisoLento!"));
	}
}

void APisoLento::RestaurarVelocidad(ACharacter* Jugador)
{
	if (Jugador)
	{
		Jugador->GetCharacterMovement()->MaxWalkSpeed = 600.0f; // Velocidad default de UE
		UE_LOG(LogTemp, Warning, TEXT("Jugador recuperó la velocidad!"));
	}
}
