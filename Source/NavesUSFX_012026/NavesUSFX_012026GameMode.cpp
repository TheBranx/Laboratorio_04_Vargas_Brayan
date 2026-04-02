#include "NavesUSFX_012026GameMode.h"
#include "Enemigo.h"
#include "Engine/StaticMeshActor.h"

void ANavesUSFX_012026GameMode::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	if (World)
	{
		// defino una matriz de 8x8 para diseñar mi laberinto, donde 1 representa un bloque y 0 un espacio vacio
		const int Filas = 8;
		const int Columnas = 8;
		int MapaLaberinto[Filas][Columnas] = {
			{1, 1, 1, 1, 1, 1, 1, 1},
			{1, 0, 0, 0, 0, 0, 0, 1},
			{1, 0, 1, 1, 1, 1, 0, 1},
			{1, 0, 1, 0, 0, 1, 0, 1},
			{1, 0, 1, 0, 0, 0, 0, 1},
			{1, 0, 1, 1, 1, 1, 1, 1},
			{1, 0, 0, 0, 0, 0, 0, 0},
			{1, 1, 1, 1, 1, 1, 1, 1}
		};

		// establezco la coordenada inicial en el mundo desde donde empezare a generar mi escenario
		FVector PosicionInicio(-600.0f, -800.0f, 150.0f);

		// recorro mi matriz para leer cada posicion y construir el mapa
		for (int i = 0; i < Filas; i++)
		{
			for (int j = 0; j < Columnas; j++)
			{
				// si encuentro un 1, calculo su ubicacion exacta y hago el spawn del bloque en el nivel
				if (MapaLaberinto[i][j] == 1)
				{
					FVector PosicionActual = PosicionInicio + FVector(i * 200.0f, j * 200.0f, 0.0f);
					AStaticMeshActor* NuevoBloque = World->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), PosicionActual, FRotator::ZeroRotator);

					if (NuevoBloque)
					{
						// le asigno una malla de cubo y lo configuro como movil para evitar errores de iluminacion
						UStaticMeshComponent* MeshComponent = NuevoBloque->GetStaticMeshComponent();
						if (MeshComponent)
						{
							MeshComponent->SetMobility(EComponentMobility::Movable);
							UStaticMesh* CuboMesh = LoadObject<UStaticMesh>(nullptr, TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));
							if (CuboMesh)
							{
								MeshComponent->SetStaticMesh(CuboMesh);
							}
						}

						// almaceno el nuevo bloque generado en mi estructura de datos personalizada
						CaminoDeBloques.Insertar(NuevoBloque);
					}
				}
			}
		}

		// defino 3 coordenadas que coinciden exactamente con los espacios vacios (0) de mi matriz
		FVector PosicionesSeguras[3] = {
			FVector(200.0f, 200.0f, 150.0f),
			FVector(600.0f, 200.0f, 150.0f),
			FVector(1200.0f, 1000.0f, 150.0f)
		};

		// instancio mis 3 naves enemigas asegurandome de mantenerlas a la misma altura del escenario
		for (int i = 0; i < 3; i++)
		{
			FVector PosicionReal = PosicionInicio + PosicionesSeguras[i];
			PosicionReal.Z = 150.0f;
			World->SpawnActor<AEnemigo>(AEnemigo::StaticClass(), PosicionReal, FRotator::ZeroRotator);
		}
	}
}