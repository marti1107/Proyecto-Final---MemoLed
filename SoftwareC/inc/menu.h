#ifndef MENU_H
#define MENU_H

#include <Arduino.h>

typedef enum {
    INIT_STATE,
    GENERATE_SEQ_STATE,
    SHOW_SEQ_STATE,
    WAITING_PLAYER_STATE,
    EV_STATE,
    GAME_OVER_STATE,
} EstadoJuego;

void ejecutarMaquinadeEstados (void);

#endif