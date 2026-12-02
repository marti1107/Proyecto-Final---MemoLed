#include <stdlib.h>
#include <time.h>
#include "../inc/menu.h"

ConfiguracionNivel obtenerParametrosNivel(int nivel) {
    ConfiguracionNivel config;

    switch (nivel) {
        case 1: // Fácil
            config.longitudSecuenciaMax = 20;
            config.CantLuces = 3;
            config.velocidadMs = 800;
            break;
        case 2: // Medio
            config.longitudSecuenciaMax = 25;
            config.CantLuces = 4;
            config.velocidadMs = 500;
            break;
        case 3: // Difícil
            config.longitudSecuenciaMax = 30;
            config.CantLuces = 5;
            config.velocidadMs = 300;
            break;
        case 4: // GOD
            config.longitudSecuenciaMax = 40;
            config.CantLuces = 5;
            config.velocidadMs = 150;
            break;
        default:
            config.longitudSecuenciaMax = MAX_SECUENCIA;
            config.CantLuces = 4;
            config.velocidadMs = 800;
            break;
    }
    return config;
}

void reiniciarPartida(DatosSimon *juego) {
    juego->puntajeActual = 0;
    juego->longitudSecuencia = 0;
    juego->pasoActualJugador = 0;
}

void generarNuevoPaso(DatosSimon *juego) {
    ConfiguracionNivel config = obtenerParametrosNivel(juego->nivelActual);

    if (juego->longitudSecuencia < config.longitudSecuenciaMax &&
        juego->longitudSecuencia < MAX_SECUENCIA) {
        int luzAleatoria = rand() % config.CantLuces;
        juego->secuencia[juego->longitudSecuencia] = luzAleatoria;
        juego->longitudSecuencia++;
    }
}

void iniciarReproduccionSecuencia(DatosSimon *juego) {
    // El firmware o interfaz lee secuencia[0 .. longitudSecuencia - 1]
    // y usa obtenerParametrosNivel(juego->nivelActual).velocidadMs
    (void)juego;
}

void gestionarGameOver(DatosSimon *juego) {
    if (juego->puntajeActual > juego->recordGlobal) {
        juego->recordGlobal = juego->puntajeActual;
    }
    juego->estadoActual = ESTADO_MENU_PRINCIPAL;
}

void ActualizarMenu(DatosSimon *juego, int entrada) {
    switch (juego->estadoActual) {
        case ESTADO_MENU_PRINCIPAL:
            switch (entrada) {
                case 1:
                    juego->cantidadJugadores = 1;
                    break;
                case 2:
                    // Consultar puntajeActual y recordGlobal
                    break;
                case 3:
                    reiniciarPartida(juego);
                    juego->estadoActual = ESTADO_GENERAR_SECUENCIA;
                    break;
                default:
                    break;
            }
            break;

        case ESTADO_GENERAR_SECUENCIA:
            generarNuevoPaso(juego);
            juego->estadoActual = ESTADO_MOSTRAR_SECUENCIA;
            break;

        case ESTADO_MOSTRAR_SECUENCIA:
            iniciarReproduccionSecuencia(juego);
            juego->estadoActual = ESTADO_ESPERAR_JUGADOR;
            break;

        case ESTADO_ESPERAR_JUGADOR:
            if (entrada == juego->secuencia[juego->pasoActualJugador]) {
                juego->pasoActualJugador++;
                if (juego->pasoActualJugador >= juego->longitudSecuencia) {
                    juego->puntajeActual++;
                    juego->pasoActualJugador = 0;
                    juego->estadoActual = ESTADO_GENERAR_SECUENCIA;
                }
            } else {
                juego->estadoActual = ESTADO_GAME_OVER;
            }
            break;

        case ESTADO_GAME_OVER:
            gestionarGameOver(juego);
            break;
    }
}