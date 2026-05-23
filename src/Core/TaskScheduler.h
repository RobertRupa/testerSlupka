#pragma once
#include <Arduino.h>

namespace Scheduler {
    using TaskFn = void (*)();

    bool init();
    bool schedule(uint32_t intervalMs, TaskFn callback);
    void poll();
}
