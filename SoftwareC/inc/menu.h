#ifndef SIMON_LOGIC_H
#define SIMON_LOGIC_H

typedef enum {
    ESTADO_MENU_PRINCIPAL,
    ESTADO_GENERAR_SECUENCIA,
    ESTADO_MOSTRAR_SECUENCIA,
    ESTADO_ESPERAR_JUGADOR,
    ESTADO_GAME_OVER
} EstadoJuego;

typedef enum {
    MODO_NIVELES,
    MODO_CAMPAL,
    MODO_INFINITO
} ModoJuego;

typedef struct {
    int longitudSecuenciaMax;
    int CantLuces;
    int velocidadMs;
} ConfiguracionNivel;

#define MAX_SECUENCIA 100

typedef struct {
    EstadoJuego estadoActual;
    ModoJuego modoJuego;
    int puntajeActual;
    int recordGlobal;
    int nivelActual;
    int cantidadJugadores;
    int longitudSecuencia;
    int pasoActualJugador;
    int secuencia[MAX_SECUENCIA];
} DatosSimon;

void inicializarJuego(DatosSimon *juego);
ConfiguracionNivel obtenerParametrosNivel(int nivel);
void reiniciarPartida(DatosSimon *juego);
void generarNuevoPaso(DatosSimon *juego);
void iniciarReproduccionSecuencia(DatosSimon *juego);
void gestionarGameOver(DatosSimon *juego);
void ActualizarMenu(DatosSimon *juego, int entrada);

#endif