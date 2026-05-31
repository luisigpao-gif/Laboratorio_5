#pragma once // Evita que este archivo se incluya múltiples veces durante la compilación.
#include "CoreMinimal.h" // Incluye tipos de datos y matemáticas básicas de Unreal Engine.
#include "GameFramework/GameModeBase.h" // Incluye la clase base principal de la que heredan los GameModes.
#include "NavesUSFX2026GameMode.generated.h" // Archivo obligatorio de reflexión de Unreal, siempre va al final.

class AGeneradorLaberinto; // Declaración adelantada: Le dice al compilador "esta clase existe", sin cargar todo su código aún.

UCLASS(MinimalAPI) // Macro que registra esta clase en el motor para poder usarla en el editor.
class ANavesUSFX2026GameMode : public AGameModeBase // Declaración de tu GameMode heredando de la base de Unreal.
{ // Abre el bloque de la clase.
	GENERATED_BODY() // Genera la lógica interna del motor para esta clase.

public: // Sección pública.
	ANavesUSFX2026GameMode(); // Constructor principal del GameMode.

protected: // Sección protegida (solo accesible aquí y en clases hijas).
	virtual void BeginPlay() override; // Método que se ejecuta una única vez al iniciar el nivel.

public: // Sección pública.
	virtual void Tick(float DeltaTime) override; // Método que se ejecuta cada fotograma del juego.

	AGeneradorLaberinto* GeneradorLaberintoInstancia; // Variable puntero para guardar y controlar tu laberinto.
}; // Cierra la clase.