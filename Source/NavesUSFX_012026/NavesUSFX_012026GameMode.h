#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TemplateLista.h" // Incluimos la estructura de datos
#include "NavesUSFX_012026GameMode.generated.h"

UCLASS()
class NAVESUSFX_012026_API ANavesUSFX_012026GameMode : public AGameModeBase
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

public:
	// Declaramos el contenedor Lista para almacenar los bloques del escenario
	ListaEnlazada<AActor*> CaminoDeBloques;
};