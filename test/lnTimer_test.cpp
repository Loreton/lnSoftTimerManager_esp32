//
// updated by ...: Loreto Notarantonio
// Date .........: 01-03-2026 16.28.28
//

#include "TimerManager.h"

TimerManager timers;

void onTimer(const char* name) {
    Serial.printf("Timer expired: %s\n", name);
}

void setup() {
    Serial.begin(115200);

    timers.add("timer01", 5000, onTimer);
    timers.add("timer02", 2000, onTimer, true); // auto reload

    timers.start("timer01");
    timers.start("timer02");
}

void loop() {
    timers.update();
}