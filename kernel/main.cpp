// VVFITT OS - integrated kernel entry point.
//
// This is an early freestanding 32-bit x86 kernel. It combines physical
// frames, a small heap, IDT/PIC, PIT, PS/2 keyboard, cooperative kernel
// services, and a VGA/serial command shell.

#include "memory.hpp"
#include "interrupts.hpp"
#include "timer.hpp"
#include "keyboard.hpp"
#include "console.hpp"
#include "heap.hpp"
#include "tasks.hpp"
#include "shell.hpp"

using u8 = unsigned char;
using u32 = unsigned int;

extern "C" u8 __kernel_start;
extern "C" u8 __kernel_end;

namespace {
constexpr u32 MULTIBOOT2_BOOT_MAGIC = 0x36D76289u;

void report_status(const char* name, bool ok) {
    console_write(name);
    console_write(ok ? "PASS\n" : "FAIL\n");
}
} // namespace

extern "C" void kernel_main(u32 boot_magic, u32 boot_info_address) {
    console_init();
    console_write("VVFITT OS: kernel entry reached\n");
    console_write("VVFITT OS: COM1 serial console ready\n");

    if (boot_magic != MULTIBOOT2_BOOT_MAGIC) {
        console_write("VVFITT OS: fatal - invalid Multiboot2 boot magic\n");
        for (;;) {
            __asm__ volatile ("cli; hlt");
        }
    }

    console_write("VVFITT OS: Multiboot2 boot protocol OK\n");

    const bool memory_ok = memory_init(
        boot_info_address,
        reinterpret_cast<u32>(&__kernel_start),
        reinterpret_cast<u32>(&__kernel_end)
    );
    report_status("Physical memory manager: ", memory_ok);
    if (memory_ok) {
        console_write("VVFITT OS: free 4 KiB frames: ");
        console_write_u32(memory_free_frames());
        console_write("\n");
    }

    const bool heap_ok = heap_init();
    report_status("Kernel heap (64 KiB): ", heap_ok);
    const bool heap_test_ok = heap_ok && heap_self_test();
    report_status("Kernel heap allocate/free/coalesce test: ", heap_test_ok);

    const bool interrupt_ok = interrupts_init() && interrupts_test();
    report_status("IDT/PIC/software interrupt: ", interrupt_ok);

    const bool pit_ok = timer_init();
    report_status("PIT timer configuration (100 Hz): ", pit_ok);

    const bool keyboard_ok = keyboard_init();
    report_status("PS/2 keyboard initialization: ", keyboard_ok);
    const bool keyboard_test_ok = keyboard_ok && keyboard_test();
    report_status("Keyboard scan-code translation test: ", keyboard_test_ok);

    const bool tasks_ok = tasks_init() && tasks_self_test();
    report_status("Cooperative kernel services: ", tasks_ok);

    const bool shell_ok = shell_self_test();
    report_status("Shell command parser: ", shell_ok);

    if (!(memory_ok && heap_test_ok && interrupt_ok && pit_ok &&
          keyboard_test_ok && tasks_ok && shell_ok)) {
        console_write("VVFITT OS: startup self-test failed; interrupts remain disabled\n");
        for (;;) {
            __asm__ volatile ("cli; hlt");
        }
    }

    console_write("VVFITT OS: all startup self-tests passed\n");

    // Enable only the PIT timer and PS/2 keyboard IRQs, after both drivers
    // and the interrupt dispatcher have been initialized.
    interrupts_enable_timer_keyboard();
    interrupts_enable_cpu();

    // Prove that timer interrupts are arriving and cooperative services run.
    while (timer_get_ticks() < 120) {
        tasks_run_ready();
        __asm__ volatile ("hlt");
    }
    tasks_run_ready();

    const bool runtime_ok =
        timer_get_ticks() >= 120 &&
        tasks_uptime_seconds() >= 1 &&
        tasks_total_runs() > 0;

    report_status("PIT IRQ and scheduler runtime test: ", runtime_ok);
    if (!runtime_ok) {
        console_write("VVFITT OS: runtime self-test failed\n");
        for (;;) {
            __asm__ volatile ("cli; hlt");
        }
    }

    console_write("VVFITT OS: interactive kernel environment ready\n");
    shell_init();

    for (;;) {
        tasks_run_ready();

        char key = 0;
        if (keyboard_read_char(&key)) {
            shell_handle_char(key);
        } else {
            __asm__ volatile ("hlt");
        }
    }
}
