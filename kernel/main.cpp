// VVFITT OS - graphical desktop kernel entry point.
#include "memory.hpp"
#include "interrupts.hpp"
#include "timer.hpp"
#include "keyboard.hpp"
#include "mouse.hpp"
#include "console.hpp"
#include "graphics.hpp"
#include "desktop.hpp"
#include "heap.hpp"
#include "tasks.hpp"
#include "shell.hpp"
#include "vfs.hpp"
#include "ata.hpp"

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
void halt_forever() {
    for (;;) __asm__ volatile ("cli; hlt");
}
} // namespace

extern "C" void kernel_main(u32 boot_magic, u32 boot_info_address) {
    console_init();
    console_write("VVFITT OS: kernel entry reached\n");
    console_write("VVFITT OS: COM1 serial console ready\n");
    if (boot_magic != MULTIBOOT2_BOOT_MAGIC) {
        console_write("VVFITT OS: fatal - invalid Multiboot2 boot magic\n");
        halt_forever();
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

    const bool ata_ok = ata_init();
    report_status("ATA primary IDE disk: ", ata_ok);
    const bool vfs_ok = ata_ok && vfs_init();
    report_status("Persistent disk filesystem: ", vfs_ok);
    if (vfs_ok) {
        console_write(vfs_was_formatted_this_boot()
            ? "VVFITT OS: formatted new disk volume\n"
            : "VVFITT OS: mounted existing disk volume\n");
    }
    const bool vfs_test_ok = vfs_ok && vfs_self_test();
    report_status("Persistent disk create/read/delete test: ", vfs_test_ok);
    const bool vfs_data_test_ok = vfs_test_ok && vfs_persistence_test();
    report_status("Persistent disk data readback test: ", vfs_data_test_ok);

    const bool interrupt_ok = interrupts_init() && interrupts_test();
    report_status("IDT/PIC/software interrupt: ", interrupt_ok);

    const bool pit_ok = timer_init();
    report_status("PIT timer configuration (100 Hz): ", pit_ok);

    const bool keyboard_ok = keyboard_init();
    report_status("PS/2 keyboard initialization: ", keyboard_ok);
    const bool keyboard_test_ok = keyboard_ok && keyboard_test();
    report_status("Keyboard scan-code translation test: ", keyboard_test_ok);

    const bool mouse_ok = mouse_init();
    report_status("PS/2 mouse initialization: ", mouse_ok);

    const bool tasks_ok = tasks_init() && tasks_self_test();
    report_status("Cooperative kernel services: ", tasks_ok);

    const bool shell_ok = shell_self_test();
    report_status("Shell command parser: ", shell_ok);

    const bool desktop_ok = desktop_init(boot_info_address);
    report_status("Multiboot2 framebuffer desktop: ", desktop_ok);
    if (desktop_ok) {
        report_status("Desktop manager self-test: ", desktop_self_test());
        console_write("VVFITT OS: framebuffer resolution ");
        console_write_u32(graphics_width());
        console_write("x");
        console_write_u32(graphics_height());
        console_write("\n");
    } else {
        console_write("VVFITT OS: framebuffer unavailable; using text shell\n");
    }

    if (!(memory_ok && heap_test_ok && ata_ok && vfs_data_test_ok && interrupt_ok && pit_ok &&
          keyboard_test_ok && tasks_ok && shell_ok)) {
        console_write("VVFITT OS: startup self-test failed\n");
        halt_forever();
    }
    console_write("VVFITT OS: all critical startup self-tests passed\n");

    interrupts_enable_timer_keyboard_mouse(mouse_ok);
    interrupts_enable_cpu();

    // Verify real PIT IRQs and cooperative service dispatch before showing UI.
    while (timer_get_ticks() < 120) {
        tasks_run_ready();
        __asm__ volatile ("hlt");
    }
    tasks_run_ready();

    const bool runtime_ok = timer_get_ticks() >= 120 &&
                            tasks_uptime_seconds() >= 1 &&
                            tasks_total_runs() > 0;
    report_status("PIT IRQ and scheduler runtime test: ", runtime_ok);
    if (!runtime_ok) halt_forever();

    if (desktop_ok) {
        desktop_start();
        console_write("VVFITT OS: graphical desktop ready\n");
    } else {
        shell_init();
        console_write("VVFITT OS: shell ready\n");
    }

    for (;;) {
        tasks_run_ready();
        char key = 0;
        const bool have_key = keyboard_read_char(&key);
        if (have_key) {
            if (desktop_ok) desktop_handle_key(key);
            else shell_handle_char(key);
        }
        if (desktop_ok) desktop_update();
        if (!have_key) __asm__ volatile ("hlt");
    }
}
