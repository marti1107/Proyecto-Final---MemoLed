// simon_logic.h
#ifndef SIMON_LOGIC_H
#define SIMON_LOGIC_H

typedef enum {
    ESTADO_MENU_PRINCIPAL,
    ESTADO_GENERAR_SECUENCIA,
    ESTADO_MOSTRAR_SECUENCIA,
    ESTADO_ESPERAR_JUGADOR,
    ESTADO_EVALUAR_PASO,
    ESTADO_GAME_OVER
} EstadoJuego_t;

typedef enum {
    MODO_NIVELES,
    MODO_CAMPAL,
    MODO_INFINITO
} ModoJuego_t;

// Estructura para guardar el estado actual del juego
typedef struct {
    EstadoJuego_t estadoActual;
    ModoJuego_t modoJuego;
    int puntajeActual;
    int recordGlobal;
    int nivelActual;
    int cantidadJugadores; // De momento seteado en 1
} ContextoSimón_t;

// Prototipos de funciones principales de la lógica
void inicializarJuego(ContextoSimón_t *juego);
void ejecutarMaquinaEstados(ContextoSimón_t *juego);
void seleccionarOpcionMenu(ContextoSimón_t *juego, int opcion);

#define MAX_SECUENCIA 100 // Límite máximo de pasos para la secuencia

typedef struct {
    EstadoJuego_t estadoActual;
    ModoJuego_t modoJuego;
    int puntajeActual;
    int recordGlobal;
    int nivelActual;
    int cantidadJugadores;
    
    // Nuevos campos para la lógica del juego
    int secuencia[MAX_SECUENCIA]; // Guarda los colores/botones (ej: 0, 1, 2, 3...)
    int longitudSecuencia;        // Cuántos pasos tiene la secuencia actual
    int pasoActualJugador;        // Por qué paso va el usuario adivinando
} ContextoSimón_t;

#endif