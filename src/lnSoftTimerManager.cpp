//
// updated by ...: Loreto Notarantonio
// Date .........: 01-03-2026 16.27.28
//

#include "lnSoftTimerManager.h"

int lnSoftTimerManager::findIndex(uint8_t id) {
    for (uint8_t i = 0; i < count; i++) {
        if (timers[i].id == id)
            return i;
    }
    return -1;
}

bool lnSoftTimerManager::add(uint8_t id,
                             const char* name,
                             uint32_t duration,
                             SoftTimerCallback cb,
                             bool autoReload) {

    if (count >= MAX_SOFT_TIMERS) return false;

    timers[count++] = {id, name, 0, duration, false, false, autoReload, cb };

    return true;
}

void lnSoftTimerManager::start(uint8_t id, uint32_t duration) {
    int i = findIndex(id);
    if (i < 0) return;

    if (duration > 0) timers[i].duration = duration;

    timers[i].startTime = millis();
    timers[i].running   = true;
    timers[i].expired   = false;
}

void lnSoftTimerManager::restart(uint8_t id, uint32_t duration) {
    start(id, duration);
}

void lnSoftTimerManager::stop(uint8_t id) {
    int i = findIndex(id);
    if (i < 0) return;

    timers[i].running = false;
}

bool lnSoftTimerManager::isRunning(uint8_t id) {
    int i = findIndex(id);
    if (i < 0) return false;
    return timers[i].running;
}

bool lnSoftTimerManager::hasExpired(uint8_t id) {
    int i = findIndex(id);
    if (i < 0) return false;
    return timers[i].expired;
}

const char* lnSoftTimerManager::name(uint8_t id) {
    int i = findIndex(id);
    if (i < 0) return "";
    return timers[i].name;
}

uint32_t lnSoftTimerManager::getRemainingTime(uint8_t id) {

    int i = findIndex(id);
    if (i < 0) return 0;

    if (!timers[i].running)
        return 0;

    uint32_t elapsed = millis() - timers[i].startTime;

    if (elapsed >= timers[i].duration)
        return 0;

    return timers[i].duration - elapsed;
}

void lnSoftTimerManager::dumpStatus(Stream& out) {

    out.println(F("=== SoftTimers ==="));

    for (uint8_t i = 0; i < count; i++) {

        out.print(F("ID: "));
        out.print(timers[i].id);

        out.print(F(" | "));
        out.print(timers[i].name);

        out.print(F(" | Running: "));
        out.print(timers[i].running);

        out.print(F(" | Remaining: "));
        out.print(getRemainingTime(timers[i].id));

        out.println(F(" ms"));
    }
}

void lnSoftTimerManager::update() {

    uint32_t now = millis();

    for (uint8_t i = 0; i < count; i++) {

        if (!timers[i].running) continue;

        if (now - timers[i].startTime >= timers[i].duration) {

            if (timers[i].autoReload)
                timers[i].startTime = now;
            else {
                timers[i].running = false;
                timers[i].expired = true;
            }

            if (timers[i].cb)
                timers[i].cb(timers[i].id);
        }
    }
}