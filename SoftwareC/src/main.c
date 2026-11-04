#include "menu.h"

// Inicializa el contexto del juego con los valores por defecto
void inicializarJuego(ContextoSimón_t *juego) {
    juego->estadoActual = ESTADO_MENU_PRINCIPAL;
    juego->modoJuego = MODO_NIVELES;
    juego->puntajeActual = 0;
    juego->recordGlobal = 0; 
    juego->nivelActual = 1;
    juego->cantidadJugadores = 1; // Fijo en 1 por ahora, preparado para 2
}

// Núcleo de la Máquina de Estados Finitos (FSM) del juego
void ejecutarMaquinaEstados(ContextoSimón_t *juego) {
    switch (juego->estadoActual) {
        
        case ESTADO_MENU_PRINCIPAL:
            // Aquí la lógica del software gestiona las opciones del menú
            break;

        case ESTADO_GENERAR_SECUENCIA:
            generarNuevoPaso(juego);
            juego->estadoActual = ESTADO_MOSTRAR_SECUENCIA;
            break;

        case ESTADO_MOSTRAR_SECUENCIA:
            iniciarReproduccionSecuencia(juego);
            // Una vez que se termina de mostrar la secuencia visual/sonora, 
            // la máquina pasa a esperar la respuesta del jugador:
            juego->estadoActual = ESTADO_ESPERAR_JUGADOR;
            break;

        case ESTADO_ESPERAR_JUGADOR:
            // Queda a la espera de los inputs de los botones
            break;

        case ESTADO_EVALUAR_PASO:
            // Compara el botón presionado con el paso actual de la secuencia
            break;

        case ESTADO_GAME_OVER:
            gestionarGameOver(juego);
            break;
    }
}

// Manejo de la navegación en el menú principal
void seleccionarOpcionMenu(ContextoSimón_t *juego, int opcion) {
    if (juego->estadoActual != ESTADO_MENU_PRINCIPAL) return;

    switch (opcion) {
        case 1:
            // Seleccionar jugadores (por ahora 1, dejamos la estructura lista para 2)
            juego->cantidadJugadores = 1; 
            break;
        case 2:
            // Ver puntajes (actual y récord global)
            break;
        case 3:
            // Iniciar juego (pasa al estado de generar secuencia según el modo elegido)
            juego->estadoActual = ESTADO_GENERAR_SECUENCIA; 
            break;
        default:
            break;
    }
}

// Parámetros de velocidad y longitud según el nivel elegido
ConfiguracionNivel_t obtenerParametrosNivel(int nivel) {
    ConfiguracionNivel_t config;
    
    switch(nivel) {
        case 1: // Fácil
            config.longitudSecuenciaMax = 3;
            config.velocidadMs = 800;
            break;
        case 2: // Medio
            config.longitudSecuenciaMax = 4;
            config.velocidadMs = 500;
            break;
        case 3: // Difícil
            config.longitudSecuenciaMax = 5;
            config.velocidadMs = 300;
            break;
        case 4: // GOD
            config.longitudSecuenciaMax = 5;
            config.velocidadMs = 150;
            break;
        default:
            config.longitudSecuenciaMax = 3;
            config.velocidadMs = 800;
            break;
    }
    return config;
}