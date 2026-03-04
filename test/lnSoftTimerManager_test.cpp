//
// updated by ...: Loreto Notarantonio
// Date .........: 01-03-2026 16.28.28
//

#include "TimerManager.h"

/*
    ---- Piccolo consiglio per i test ----
    Quando sperimenti, prova casi diversi:
    timer singolo
    molti timer contemporanei
    timer che si creano e distruggono
    timer periodici vs one-shot
    callback leggere vs pesanti
    integrazione nel loop reale del tuo progetto ESP32
    Se regge questi scenari, allora hai un mattone solidissimo.
*/

lnSoftTimerManager timers;

void onTimer(const char* name) {
    Serial.printf("Timer expired: %s\n", name);
}

void setup() {
    Serial.begin(115200);

    timers.add(TMR_PUMP_TIMEOUT,
               "Pump auto-off",
               30*60*1000,
               onTimer);

    timers.add(TMR_LED_BLINK,
               "LED blink",
               500,
               onTimer,
               true);

    timers.start(TMR_PUMP_TIMEOUT);
    timers.start(TMR_LED_BLINK);
}

void loop() {
    timers.update();
}