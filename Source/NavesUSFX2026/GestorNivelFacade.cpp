#include "GestorNivelFacade.h" // Incluye el archivo de cabecera de nuestra propia fachada.
#include "FabricaAlienigena.h" // Incluye la fábrica para poder delegarle la creación de objetos.
#include "GestorOleadas.h" // Incluye el gestor de oleadas para poder manejar el patrón Observer.
#include "Enemigo.h" // Incluye la clase enemigo para poder manipular los punteros generados.

AGestorNivelFacade::AGestorNivelFacade() // Definición del constructor de la clase.
{ // Abre el bloque del constructor.
	PrimaryActorTick.bCanEverTick = false; // Desactiva el Tick para ahorrar memoria, ya que la fachada solo ejecuta órdenes específicas, no necesita actualizarse por frame.
} // Cierra el bloque del constructor.

void AGestorNivelFacade::BeginPlay() // Definición del método de inicio.
{ // Abre el bloque de BeginPlay.
	Super::BeginPlay(); // Llama al comportamiento base del motor para evitar crasheos.
} // Cierra el bloque de BeginPlay.

void AGestorNivelFacade::Tick(float DeltaTime) // Definición del método de actualización por fotograma.
{ // Abre el bloque de Tick.
	Super::Tick(DeltaTime); // Ejecuta el tick de la clase padre.
} // Cierra el bloque de Tick.

void AGestorNivelFacade::PrepararNivelCompleto() // Definición de la función compleja que será simplificada para el cliente.
{ // Abre el bloque de la función principal.
	UE_LOG(LogTemp, Warning, TEXT("FACADE: Iniciando protocolo de preparacion de nivel...")); // Imprime en consola que el Facade ha tomado el control.

	UWorld* World = GetWorld(); // Obtiene y guarda el puntero al mundo actual en una variable local.
	if (!World) return; // Verifica si el mundo es nulo; si es así, aborta la ejecución por seguridad.

	// 1. El Facade maneja el Subsistema de Fábrica
	AFabricaAlienigena* Fabrica = World->SpawnActor<AFabricaAlienigena>(AFabricaAlienigena::StaticClass()); // Instancia la fábrica alienígena en el mundo.

	// 2. El Facade maneja el Subsistema de Observación
	AGestorOleadas* Gestor = World->SpawnActor<AGestorOleadas>(AGestorOleadas::StaticClass()); // Instancia el cerebro de las oleadas en el mundo.

	if (Fabrica && Gestor) // Comprueba estrictamente que ambos subsistemas se crearon correctamente en la memoria.
	{ // Abre el bloque if.
		for (int i = 0; i < 3; i++) // Inicia un bucle para crear un pequeño escuadrón de 3 enemigos iniciales.
		{ // Abre el bloque for.
			FVector Posicion = FVector(i * 300.0f, 500.0f, 200.0f); // Calcula matemáticamente una posición separada para cada enemigo.

			// El Facade ordena a la fábrica crear al enemigo, ocultando el SpawnActor directo
			AEnemigo* NuevoEnemigo = Fabrica->CrearEnemigo(Posicion); // Llama al método de la fábrica y guarda el enemigo devuelto.

			if (NuevoEnemigo) // Verifica que el enemigo devuelto por la fábrica no sea un puntero vacío.
			{ // Abre el bloque if del enemigo.
				NuevoEnemigo->Suscribir(Gestor); // Conecta automáticamente el patrón Observer: inscribe al gestor en la lista del enemigo.
			} // Cierra el bloque if del enemigo.
		} // Cierra el bloque for.
		UE_LOG(LogTemp, Warning, TEXT("FACADE: Nivel preparado. Enemigos instanciados y observadores conectados.")); // Notifica en consola que el trabajo complejo terminó exitosamente.
	} // Cierra el bloque if de subsistemas.
} // Cierra la función principal.