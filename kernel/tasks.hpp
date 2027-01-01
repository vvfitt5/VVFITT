#pragma once

using u32 = unsigned int;

extern "C" bool tasks_init();
extern "C" void tasks_run_ready();
extern "C" u32 tasks_count();
extern "C" u32 tasks_total_runs();
extern "C" u32 tasks_uptime_seconds();
extern "C" bool tasks_self_test();
