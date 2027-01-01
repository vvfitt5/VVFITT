// VVFITT OS - cooperative kernel-service scheduler.
//
// This schedules short kernel services on the main kernel loop. It is not
// preemptive multitasking, does not switch stacks, and does not provide
// user-process isolation. Those require a later context-switching milestone.

#include "timer.hpp"

using u32 = unsigned int;

namespace {
using TaskEntry = void (*)();

struct KernelTask {
    const char* name;
    u32 period_ticks;
    u32 last_run;
    u32 run_count;
    TaskEntry entry;
};

KernelTask task_table[4];
u32 task_total = 0;
u32 uptime_seconds = 0;
u32 heartbeat_count = 0;
bool scheduler_ready = false;

void uptime_service() {
    ++uptime_seconds;
}

void heartbeat_service() {
    ++heartbeat_count;
}
} // namespace

extern "C" bool tasks_init() {
    task_total = 0;
    uptime_seconds = 0;
    heartbeat_count = 0;

    task_table[task_total++] = {"uptime", 100, timer_get_ticks(), 0, uptime_service};
    task_table[task_total++] = {"heartbeat", 10, timer_get_ticks(), 0, heartbeat_service};

    scheduler_ready = true;
    return true;
}

extern "C" void tasks_run_ready() {
    if (!scheduler_ready) {
        return;
    }

    const u32 now = timer_get_ticks();
    for (u32 i = 0; i < task_total; ++i) {
        KernelTask& task = task_table[i];
        if (static_cast<u32>(now - task.last_run) >= task.period_ticks) {
            // Update the deadline before invoking the task to avoid re-entry.
            task.last_run = now;
            ++task.run_count;
            if (task.entry != nullptr) {
                task.entry();
            }
        }
    }
}

extern "C" u32 tasks_count() {
    return scheduler_ready ? task_total : 0;
}

extern "C" u32 tasks_total_runs() {
    u32 total = 0;
    for (u32 i = 0; i < task_total; ++i) {
        total += task_table[i].run_count;
    }
    return total;
}

extern "C" u32 tasks_uptime_seconds() {
    return uptime_seconds;
}

extern "C" bool tasks_self_test() {
    return scheduler_ready && task_total == 2 &&
           task_table[0].period_ticks == 100 &&
           task_table[1].period_ticks == 10;
}


extern "C" bool tasks_get_info(u32 index, char* name, u32 name_capacity,
                                u32* period_ticks, u32* run_count) {
    if (!scheduler_ready || index >= task_total) return false;
    const KernelTask& task = task_table[index];
    if (name != nullptr && name_capacity != 0) {
        u32 i = 0;
        if (task.name != nullptr) {
            while (task.name[i] && i + 1 < name_capacity) {
                name[i] = task.name[i];
                ++i;
            }
        }
        name[i] = '\0';
    }
    if (period_ticks) *period_ticks = task.period_ticks;
    if (run_count) *run_count = task.run_count;
    return true;
}
