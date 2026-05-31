#include "NavesUSFX2026GameMode.h" // Incluye la propia cabecera del GameMode.
#include "NavesUSFX2026Pawn.h" // Incluye a tu nave principal para asignarla por defecto.
#include "GeneradorLaberinto.h" // Incluye la clase del laberinto para poder spawnearlo.
#include "Bonus.h" // Incluye la clase Bonus para probar el patrón Singleton.
#include "EnemigoAnimal.h" // Incluye tu enemigo animal para spawnearlo de prueba.
#include "GestorNivelFacade.h" // ¡MAGIA!: Incluimos nuestra Fachada que se encargará de todo el trabajo pesado.
#include "Engine/World.h" // Incluye el control del Mundo para poder instanciar cosas.

ANavesUSFX2026GameMode::ANavesUSFX2026GameMode() // Implementación del constructor principal.
{ // Abre constructor.
	DefaultPawnClass = ANavesUSFX2026Pawn::StaticClass(); // Le indica al motor qué nave debe controlar el jugador al arrancar.
	// ELIMINADO: El CreateDefaultSubobject del laberinto se borró para evitar el Fatal Error.
} // Cierra constructor.

void ANavesUSFX2026GameMode::BeginPlay() // Implementación del método de inicio.
{ // Abre BeginPlay.
	Super::BeginPlay(); // Llama a la lógica base de Unreal para iniciar el GameMode correctamente.

	UWorld* World = GetWorld(); // Obtiene el puntero al mundo actual y lo guarda en la variable 'World'.
	if (!World) // Verifica si el mundo falló al cargar.
	{ // Abre if.
		UE_LOG(LogTemp, Error, TEXT("GameMode: World no valido.")); // Manda un error rojo a la consola.
		return; // Aborta toda la ejecución para que el juego no crashee.
	} // Cierra if.

	// =========================================================
	// 1. GENERACIÓN DEL ENTORNO Y SINGLETON (Tu código original)
	// =========================================================

	// Spawnea (crea) el Actor de tu laberinto en el centro exacto del mapa (0,0,0) y lo guarda en su puntero.
	GeneradorLaberintoInstancia = World->SpawnActor<AGeneradorLaberinto>(AGeneradorLaberinto::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);

	if (GeneradorLaberintoInstancia) // Confirma que el laberinto se creó sin problemas en memoria.
	{ // Abre if.
		UE_LOG(LogTemp, Warning, TEXT("GameMode: ALaberintoGenerador creado correctamente.")); // Imprime aviso de éxito.
	} // Cierra if.

	for (int i = 0; i < 30; i++) // Bucle que intenta acceder a la instancia única del Bonus (Singleton) 30 veces.
	{ // Abre bucle for.
		ABonus* BonusActual = ABonus::GetInstancia(World); // Llama al método estático del Singleton para obtener la única instancia.
		if (BonusActual) // Verifica que el puntero devuelto no sea nulo.
		{ // Abre if.
			// Imprime las coordenadas de esa instancia única en la consola.
			UE_LOG(LogTemp, Warning, TEXT("GameMode: Bloque %d en posicion (%f, %f, %f)"), i, BonusActual->GetActorLocation().X, BonusActual->GetActorLocation().Y, BonusActual->GetActorLocation().Z);
		} // Cierra if.
	} // Cierra bucle for.

	// Crea un enemigo animal de prueba en una posición alejada del laberinto para que no se atasque.
	World->SpawnActor<AEnemigoAnimal>(AEnemigoAnimal::StaticClass(), FVector(500.0f, 0.0f, 200.0f), FRotator::ZeroRotator);

	// =========================================================
	// 2. PRUEBA DEL PATRÓN FACADE (Preguntas 1 y 2 ocultas)
	// =========================================================

	// Instancia el Actor "GestorNivelFacade" en el mundo. Este actor será nuestro contratista general.
	AGestorNivelFacade* FacadeDelJuego = World->SpawnActor<AGestorNivelFacade>(AGestorNivelFacade::StaticClass());

	if (FacadeDelJuego) // Verifica que la fachada se generó exitosamente.
	{ // Abre if.
		// Con UNA SOLA LÍNEA, mandamos a crear la fábrica, el gestor de oleadas, los enemigos y a suscribirlos.
		FacadeDelJuego->PrepararNivelCompleto();
	} // Cierra if.
} // Cierra BeginPlay.

void ANavesUSFX2026GameMode::Tick(float DeltaTime) // Implementación del tick.
{ // Abre Tick.
	Super::Tick(DeltaTime); // Ejecuta la actualización por frame del padre.
} // Cierra Tick.