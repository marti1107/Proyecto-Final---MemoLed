#include <stdlib.h>
#include <time.h>
#include "../inc/menu.h"

void inicializarJuego(DatosSimon *juego) {
    srand((unsigned int)time(NULL));
    juego->estadoActual = ESTADO_MENU_PRINCIPAL;
    juego->modoJuego = MODO_NIVELES;
    juego->puntajeActual = 0;
    juego->recordGlobal = 0;
    juego->nivelActual = 1;
    juego->cantidadJugadores = 1;
    juego->longitudSecuencia = 0;
    juego->pasoActualJugador = 0;
}
