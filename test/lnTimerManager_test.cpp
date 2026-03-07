//
// updated by ...: Loreto Notarantonio
// Date .........: 01-03-2026 16.28.28
//

#include "lnTimerManager.h"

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

lnTimerManager timers;


enum TimerID {
    TMR_PUMP_TIMEOUT,
    TMR_WIFI_RETRY,
    TMR_LED_BLINK,
    TMR_15_SEC,
    TMR_30_SEC,
    TMR_60_SEC,
};

// void onTimer(const char* name) {
//     Serial.printf("Timer expired: %s\n", name);
// }

void onTimer(uint8_t id) {
    Serial.printf("[%ld] - Timer expired: %s\n", millis(), timers.name(id));
}

#define SEC_1 1000
#define SEC_15 15*1000
#define SEC_30 30*1000
#define SEC_60 60*1000
#define AUTO_RELOAD true

void setup() {
    Serial.begin(115200);

    // timers.add(TMR_PUMP_TIMEOUT, "Pump auto-off", 30*60*1000, onTimer);
    // timers.start(TMR_PUMP_TIMEOUT);
    // timers.add(TMR_LED_BLINK, "LED blink", 500, onTimer, true);
    // timers.start(TMR_LED_BLINK);

    timers.add(TMR_15_SEC, "SEC_15", SEC_15, onTimer, AUTO_RELOAD);
    timers.add(TMR_30_SEC, "SEC_30", SEC_30, onTimer, AUTO_RELOAD);
    timers.add(TMR_60_SEC, "SEC_60", SEC_60, onTimer, AUTO_RELOAD);

    timers.start(TMR_15_SEC);
    timers.start(TMR_30_SEC);
    timers.start(TMR_60_SEC);


}

void loop() {
    timers.update();
}