#include <Arduino.h>

extern "C" {
#include "../../SoftwareC/inc/menu.h"
}

// Ajustá estos pines según tu conexión física (no se agregan variables al estado del juego)
#define NUM_LUCES_MAX 5
static const int PINES_LEDS[NUM_LUCES_MAX] = {2, 4, 5, 18, 19};
static const int PINES_BOTONES[NUM_LUCES_MAX] = {12, 13, 14, 27, 26};
static const int PIN_BUZZER = 25;
static const int PIN_BOTON_INICIAR = 33;

// Frecuencias base en Hz asociadas a cada índice de luz (0..4)
static const int TONOS_LUCES[NUM_LUCES_MAX] = {262, 330, 392, 440, 523};

static DatosSimon juego;
static int ultimoEstadoBoton[NUM_LUCES_MAX] = {HIGH, HIGH, HIGH, HIGH, HIGH};
static int ultimoEstadoInicio = HIGH;

static void sonarTono(int indiceLuz, int duracionMs) {
    if (indiceLuz >= 0 && indiceLuz < NUM_LUCES_MAX) {
        tone(PIN_BUZZER, TONOS_LUCES[indiceLuz], duracionMs);
    }
}

static void reproducirSecuenciaFirmware(DatosSimon *estadoJuego) {
    iniciarReproduccionSecuencia(estadoJuego);
    ConfiguracionNivel cfg = obtenerParametrosNivel(estadoJuego->nivelActual);

    for (int i = 0; i < estadoJuego->longitudSecuencia; i++) {
        int luz = estadoJuego->secuencia[i];
        if (luz >= 0 && luz < cfg.CantLuces && luz < NUM_LUCES_MAX) {
            digitalWrite(PINES_LEDS[luz], HIGH);
            sonarTono(luz, cfg.velocidadMs / 2);
            delay(cfg.velocidadMs);
            digitalWrite(PINES_LEDS[luz], LOW);
            noTone(PIN_BUZZER);
            delay(cfg.velocidadMs / 4);
        }
    }
}

static int leerBotonJugador(int cantLuces) {
    int limite = (cantLuces < NUM_LUCES_MAX) ? cantLuces : NUM_LUCES_MAX;

    for (int i = 0; i < limite; i++) {
        int lectura = digitalRead(PINES_BOTONES[i]);
        if (ultimoEstadoBoton[i] == HIGH && lectura == LOW) {
            delay(25); // Antirrebote simple
            if (digitalRead(PINES_BOTONES[i]) == LOW) {
                ultimoEstadoBoton[i] = lectura;
                digitalWrite(PINES_LEDS[i], HIGH);
                sonarTono(i, 150);
                delay(150);
                digitalWrite(PINES_LEDS[i], LOW);
                noTone(PIN_BUZZER);
                return i;
            }
        }
        ultimoEstadoBoton[i] = lectura;
    }

    return -1;
}

static bool botonInicioPresionado() {
    int lectura = digitalRead(PIN_BOTON_INICIAR);
    bool presionado = (ultimoEstadoInicio == HIGH && lectura == LOW);
    if (presionado) {
        delay(25);
        presionado = (digitalRead(PIN_BOTON_INICIAR) == LOW);
    }
    ultimoEstadoInicio = lectura;
    return presionado;
}

static void enviarPuntajesSerial() {
    Serial.print("SCORE:");
    Serial.print(juego.puntajeActual);
    Serial.print(":");
    Serial.println(juego.recordGlobal);
}

static void procesarComandoSerial() {
    while (Serial.available() > 0) {
        String cmd = Serial.readStringUntil('\n');
        cmd.trim();
        if (cmd.length() == 0) continue;

        if (cmd.startsWith("MODO:")) {
            int m = cmd.substring(5).toInt();
            if (m == MODO_NIVELES || m == MODO_CAMPAL || m == MODO_INFINITO) {
                juego.modoJuego = (ModoJuego)m;
            }
        } else if (cmd.startsWith("NIVEL:")) {
            int n = cmd.substring(6).toInt();
            if (n >= 1 && n <= 4) {
                juego.nivelActual = n;
            }
        } else if (cmd == "START") {
            reiniciarPartida(&juego);
            juego.estadoActual = ESTADO_GENERAR_SECUENCIA;
        } else if (cmd == "GET_SCORE") {
            enviarPuntajesSerial();
        }
    }
}

void setup() {

    Serial.begin(115200);
    delay(200);

    for (int i = 0; i < NUM_LUCES_MAX; i++) {
        pinMode(PINES_LEDS[i], OUTPUT);
        digitalWrite(PINES_LEDS[i], LOW);
        pinMode(PINES_BOTONES[i], INPUT_PULLUP);
    }

    pinMode(PIN_BUZZER, OUTPUT);
    pinMode(PIN_BOTON_INICIAR, INPUT_PULLUP);

    inicializarJuego(&juego);
    Serial.print("Estado actual: ");
    Serial.println(juego.estadoActual);
    Serial.print("Pin 33: ");
    Serial.println(digitalRead(PIN_BOTON_INICIAR));
}

void loop() {
    Serial.print("Estado actual: ");
    Serial.println(juego.estadoActual);
    Serial.print("Pin 33: ");
    Serial.println(digitalRead(PIN_BOTON_INICIAR));
    ConfiguracionNivel cfg = obtenerParametrosNivel(juego.nivelActual);

    switch (juego.estadoActual) {
        case ESTADO_MENU_PRINCIPAL:
            if (botonInicioPresionado()) {
                ActualizarMenu(&juego, 3); // Inicia partida según tu lógica actual
            }
            break;

        case ESTADO_GENERAR_SECUENCIA:
            ActualizarMenu(&juego, 0);
            break;

        case ESTADO_MOSTRAR_SECUENCIA:
            reproducirSecuenciaFirmware(&juego);
            ActualizarMenu(&juego, 0);
            break;

        case ESTADO_ESPERAR_JUGADOR: {
            int boton = leerBotonJugador(cfg.CantLuces);
            if (boton != -1) {
                ActualizarMenu(&juego, boton);
            }
            break;
        }

        case ESTADO_GAME_OVER:
            // Feedback corto de error en buzzer y luces
            for (int i = 0; i < cfg.CantLuces && i < NUM_LUCES_MAX; i++) {
                digitalWrite(PINES_LEDS[i], HIGH);
            }
            tone(PIN_BUZZER, 150, 400);
            delay(400);
            noTone(PIN_BUZZER);
            for (int i = 0; i < cfg.CantLuces && i < NUM_LUCES_MAX; i++) {
                digitalWrite(PINES_LEDS[i], LOW);
            }
            ActualizarMenu(&juego, 0);
            break;
    }
}