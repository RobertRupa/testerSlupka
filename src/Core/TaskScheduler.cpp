#include "Core/TaskScheduler.h"

namespace Scheduler {

    namespace {
        static constexpr size_t kMaxTasks = 8;

        struct Task {
            uint32_t intervalMs = 0;
            uint32_t lastRunMs = 0;
            TaskFn callback = nullptr;
        };

        static Task s_tasks[kMaxTasks];
        static size_t s_taskCount = 0;
    }

    bool init()
    {
        s_taskCount = 0;
        for (size_t i = 0; i < kMaxTasks; ++i) {
            s_tasks[i].intervalMs = 0;
            s_tasks[i].lastRunMs = 0;
            s_tasks[i].callback = nullptr;
        }
        return true;
    }

    bool schedule(uint32_t intervalMs, TaskFn callback)
    {
        if (s_taskCount >= kMaxTasks || callback == nullptr || intervalMs == 0) {
            return false;
        }

        s_tasks[s_taskCount].intervalMs = intervalMs;
        s_tasks[s_taskCount].lastRunMs = millis();
        s_tasks[s_taskCount].callback = callback;
        ++s_taskCount;
        return true;
    }

    void poll()
    {
        uint32_t now = millis();
        for (size_t i = 0; i < s_taskCount; ++i) {
            Task &task = s_tasks[i];
            if (task.callback == nullptr) {
                continue;
            }
            if ((now - task.lastRunMs) >= task.intervalMs) {
                task.lastRunMs = now;
                task.callback();
            }
        }
    }
}
