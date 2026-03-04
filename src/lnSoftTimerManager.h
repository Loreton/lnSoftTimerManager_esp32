//
// updated by ...: Loreto Notarantonio
// Date .........: 01-03-2026 16.27.28
//

#pragma once
#include <Arduino.h>

#define MAX_SOFT_TIMERS 10

typedef void (*SoftTimerCallback)(uint8_t id);

class lnSoftTimerManager {
    private:

        struct TimerItem {
            uint8_t     id;
            const char* name;
            uint32_t    startTime;
            uint32_t    duration;
            bool        running;
            bool        expired;
            bool        autoReload;
            SoftTimerCallback cb;
        };

        TimerItem timers[MAX_SOFT_TIMERS];
        uint8_t   count = 0;

        int findIndex(uint8_t id);
        uint32_t getRemainingTime(uint8_t id);
        void dumpStatus(Stream& out);

    public:

        bool add(uint8_t id, const char* name, uint32_t duration, SoftTimerCallback cb = nullptr, bool autoReload = false);
        void start(uint8_t id, uint32_t duration = 0);
        void restart(uint8_t id, uint32_t duration = 0);
        void stop(uint8_t id);

        bool isRunning(uint8_t id);
        bool hasExpired(uint8_t id);

        const char* name(uint8_t id);

        void update();
};