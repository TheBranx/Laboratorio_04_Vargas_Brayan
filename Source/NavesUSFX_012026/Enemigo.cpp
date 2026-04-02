#include "Enemigo.h"

// en mi constructor inicializo el componente visual de la nave, le asigno la malla y defino su velocidad base de patrullaje
AEnemigo::AEnemigo()
{
	PrimaryActorTick.bCanEverTick = true;

	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Torus.Shape_Torus'"));
	if (MallaAsset.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaAsset.Object);
	}

	VelocidadMovimiento = 300.0f;
}

// apenas inicia la partida, llamo a mi funcion generadora para asignarle inmediatamente un destino a la nave
void AEnemigo::BeginPlay()
{
	Super::BeginPlay();
	GenerarNuevaPosicion();
}

// en cada frame gestiono el movimiento vectorial y las colisiones de mi nave dentro del laberinto
void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector PosicionActual = GetActorLocation();

	// verifico si la nave ya alcanzo su destino actual para solicitar uno nuevo
	if (FVector::Dist(PosicionActual, PosicionDestino) < 10.0f)
	{
		GenerarNuevaPosicion();
	}
	else
	{
		// calculo el vector de direccion y muevo la nave utilizando el parametro Sweep para detectar colisiones
		FVector Direccion = (PosicionDestino - PosicionActual).GetSafeNormal();
		FVector NuevaPosicion = PosicionActual + (Direccion * VelocidadMovimiento * DeltaTime);

		FHitResult Hit;
		SetActorLocation(NuevaPosicion, true, &Hit);

		// si la nave choca contra un bloque de mi estructura de datos, aplico la logica de rebote
		if (Hit.bBlockingHit)
		{
			// utilizo la normal del impacto para despegar mi nave de la pared de forma perpendicular y segura
			FVector DireccionDeEscape = Hit.ImpactNormal;
			FVector PosicionSegura = PosicionActual + (DireccionDeEscape * 10.0f);
			SetActorLocation(PosicionSegura, true);

			// le agrego un desvio aleatorio a la direccion de escape para simular navegacion por pasillos
			float DesvioX = FMath::RandRange(-0.8f, 0.8f);
			float DesvioY = FMath::RandRange(-0.8f, 0.8f);

			// normalizo el vector resultante y defino un nuevo objetivo alejado de la pared
			FVector DireccionRebote = FVector(DireccionDeEscape.X + DesvioX, DireccionDeEscape.Y + DesvioY, 0.0f).GetSafeNormal();
			PosicionDestino = PosicionActual + (DireccionRebote * 800.0f);
		}
	}
}

// funcion de apoyo para generar coordenadas aleatorias manteniendo estrictamente la altura constante
void AEnemigo::GenerarNuevaPosicion()
{
	float X = FMath::RandRange(-1000.0f, 1000.0f);
	float Y = FMath::RandRange(-1000.0f, 1000.0f);
	PosicionDestino = FVector(X, Y, 150.0f);
}