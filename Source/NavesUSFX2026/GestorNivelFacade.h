#pragma once // Directiva que evita que este archivo se incluya más de una vez durante la compilación.
#include "CoreMinimal.h" // Incluye los tipos de datos básicos y matemáticos del motor Unreal Engine.
#include "GameFramework/Actor.h" // Incluye la clase base Actor, ya que nuestra fachada existirá en el mundo.
#include "GestorNivelFacade.generated.h" // Archivo obligatorio de macros generado automáticamente por el motor.

UCLASS() // Macro que le dice al motor de Unreal que esta clase debe ser registrada en su sistema.
class NAVESLAB01USFX_API AGestorNivelFacade : public AActor // Declaración de la clase que hereda públicamente de AActor.
{ // Abre el cuerpo de la clase.
	GENERATED_BODY() // Inserta el código interno necesario para que funcione la reflexión de Unreal.

public:	// Define que los elementos debajo de esta línea serán de acceso público.
	AGestorNivelFacade(); // Declaración del constructor por defecto de nuestra fachada.

protected: // Define que los elementos debajo serán accesibles solo por esta clase y sus clases hijas.
	virtual void BeginPlay() override; // Declaración del método que se ejecuta al inicio del juego.

public:	// Vuelve a abrir la sección pública para declarar los métodos operativos.
	virtual void Tick(float DeltaTime) override; // Declaración del método que se ejecuta en cada fotograma.

	void PrepararNivelCompleto(); // Declaración del método principal del Facade que ocultará toda la complejidad.
}; // Cierra la declaración de la clase GestorNivelFacade.