// Dentro de tu archivo de lógica de software (ej. simon_logic.c)

typedef struct {
    int longitudSecuenciaMax;
    int velocidadMs; // Tiempo de encendido/apagado de cada LED en milisegundos
} ConfiguracionNivel_t;

ConfiguracionNivel_t obtenerParametrosNivel(int nivel) {
    ConfiguracionNivel_t config;
    
    switch(nivel) {
        case 1: // Fácil
            config.longitudSecuenciaMax = 3;
            config.velocidadMs = 800; // Media-baja
            break;
        case 2: // Medio
            config.longitudSecuenciaMax = 4;
            config.velocidadMs = 500; // Media
            break;
        case 3: // Difícil
            config.longitudSecuenciaMax = 5;
            config.velocidadMs = 300; // Alta
            break;
        case 4: // GOD
            config.longitudSecuenciaMax = 5;
            config.velocidadMs = 150; // Muy rápida
            break;
        default:
            config.longitudSecuenciaMax = 3;
            config.velocidadMs = 800;
            break;
    }
    return config;
}

// Inicializa o reinicia las variables de la partida
void reiniciarPartida(ContextoSimón_t *juego) {
    juego->puntajeActual = 0;
    juego->longitudSecuencia = 0;
    juego->pasoActualJugador = 0;
}

// Genera un nuevo paso aleatorio en la secuencia (0 a 3, o según los colores del nivel)
void generarNuevoPaso(ContextoSimón_t *juego) {
    ConfiguracionNivel_t config = obtenerParametrosNivel(juego->nivelActual);
    
    // Si todavía no alcanzamos el límite de longitud para este nivel o modo
    if (juego->longitudSecuencia < MAX_SECUENCIA) {
        // Genera un número aleatorio entre 0 y (config.longitudSecuenciaMax - 1)
        // Nota: Acá usamos una función genérica de rand() de C estándar
        int colorAleatorio = rand() % config.longitudSecuenciaMax;
        
        juego->secuencia[juego->longitudSecuencia] = colorAleatorio;
        juego->longitudSecuencia++;
    }
}

// Evalúa el botón que presiona el jugador (recibe el ID del botón presionado, ej: 0, 1, 2...)
void evaluarEntradaJugador(ContextoSimón_t *juego, int botonPresionado) {
    if (juego->estadoActual != ESTADO_ESPERAR_JUGADOR) return;

    // Compara el botón del usuario con el paso actual de la secuencia
    if (botonPresionado == juego->secuencia[juego->pasoActualJugador]) {
        // ¡Acertó este paso! Avanzamos al siguiente
        juego->pasoActualJugador++;

        // ¿Terminó toda la secuencia de este turno?
        if (juego->pasoActualJugador >= juego->longitudSecuencia) {
            juego->puntajeActual++; // Suma puntos
            juego->pasoActualJugador = 0; // Resetea para el próximo turno
            
            // Pasa de nuevo a generar secuencia para agregar el siguiente nivel/paso
            juego->estadoActual = ESTADO_GENERAR_SECUENCIA; 
        }
    } else {
        // ¡Erró! Va directo a Game Over
        if (juego->puntajeActual > juego->recordGlobal) {
            juego->recordGlobal = juego->puntajeActual; // Actualiza el récord si lo superó
        }
        juego->estadoActual = ESTADO_GAME_OVER;
    }
}

// Prepara la reproducción de la secuencia actual
void iniciarReproduccionSecuencia(ContextoSimón_t *juego) {
    // Aquí el software indica que se va a mostrar la secuencia hasta el paso actual (juego->longitudSecuencia)
    // El firmware de tu compañero leerá esto para saber qué LEDs encender y qué sonidos reproducir.
}

// Gestiona el estado de Game Over y el récord
void gestionarGameOver(ContextoSimón_t *juego) {
    // Actualiza el récord global si el puntaje actual lo supera
    if (juego->puntajeActual > juego->recordGlobal) {
        juego->recordGlobal = juego->puntajeActual;
    }
    
    // Aquí podrías dejar listo para volver al menú principal automáticamente o esperar una tecla
    // juego->estadoActual = ESTADO_MENU_PRINCIPAL;
}