// VVFITT OS - interactive kernel command shell.

#include "console.hpp"
#include "memory.hpp"
#include "heap.hpp"
#include "timer.hpp"
#include "tasks.hpp"

using u32 = unsigned int;

namespace {
constexpr u32 INPUT_CAPACITY = 96;
char input_line[INPUT_CAPACITY];
u32 input_length = 0;

enum Command {
    CMD_UNKNOWN,
    CMD_HELP,
    CMD_ABOUT,
    CMD_VERSION,
    CMD_CLEAR,
    CMD_MEM,
    CMD_HEAP,
    CMD_UPTIME,
    CMD_TASKS,
    CMD_ECHO,
    CMD_SELFTEST
};

bool token_equal(const char* start, u32 length, const char* expected) {
    u32 i = 0;
    while (expected[i] != '\0') {
        if (i >= length || start[i] != expected[i]) {
            return false;
        }
        ++i;
    }
    return i == length;
}

const char* skip_spaces(const char* text) {
    while (*text == ' ' || *text == '\t') {
        ++text;
    }
    return text;
}

Command parse_command(const char* line, const char** arguments) {
    const char* start = skip_spaces(line);
    u32 length = 0;
    while (start[length] != '\0' && start[length] != ' ' && start[length] != '\t') {
        ++length;
    }

    const char* rest = skip_spaces(start + length);
    if (arguments != nullptr) {
        *arguments = rest;
    }

    if (token_equal(start, length, "help")) return CMD_HELP;
    if (token_equal(start, length, "about")) return CMD_ABOUT;
    if (token_equal(start, length, "version")) return CMD_VERSION;
    if (token_equal(start, length, "clear")) return CMD_CLEAR;
    if (token_equal(start, length, "mem")) return CMD_MEM;
    if (token_equal(start, length, "heap")) return CMD_HEAP;
    if (token_equal(start, length, "uptime")) return CMD_UPTIME;
    if (token_equal(start, length, "tasks")) return CMD_TASKS;
    if (token_equal(start, length, "echo")) return CMD_ECHO;
    if (token_equal(start, length, "selftest")) return CMD_SELFTEST;
    return CMD_UNKNOWN;
}

void print_prompt() {
    console_write("vvfitt> ");
}

void print_help() {
    console_write("Commands:\n");
    console_write("  help      show this list\n");
    console_write("  about     system information\n");
    console_write("  version   kernel version\n");
    console_write("  clear     clear the screen\n");
    console_write("  mem       physical memory status\n");
    console_write("  heap      kernel heap status\n");
    console_write("  uptime    system uptime\n");
    console_write("  tasks     kernel service scheduler\n");
    console_write("  echo TEXT print text\n");
    console_write("  selftest  run kernel heap checks\n");
}

void execute_command(const char* line) {
    const char* arguments = nullptr;
    const Command command = parse_command(line, &arguments);

    switch (command) {
        case CMD_HELP:
            print_help();
            break;

        case CMD_ABOUT:
            console_write("VVFITT OS - independent 32-bit x86 kernel.\n");
            console_write("Boot: GRUB / Multiboot2. Language: C++ and Assembly.\n");
            break;

        case CMD_VERSION:
            console_write("VVFITT OS 0.1.0-dev\n");
            break;

        case CMD_CLEAR:
            console_clear();
            break;

        case CMD_MEM:
            console_write("Free physical frames (4 KiB each): ");
            console_write_u32(memory_free_frames());
            console_write("\nFree physical memory (KiB): ");
            console_write_u32(memory_free_frames() * 4u);
            console_write("\n");
            break;

        case CMD_HEAP:
            console_write("Kernel heap free bytes: ");
            console_write_u32(heap_free_bytes());
            console_write("\n");
            break;

        case CMD_UPTIME:
            console_write("Uptime seconds: ");
            console_write_u32(tasks_uptime_seconds());
            console_write("\n");
            break;

        case CMD_TASKS:
            console_write("Cooperative kernel services: ");
            console_write_u32(tasks_count());
            console_write("\nService dispatches: ");
            console_write_u32(tasks_total_runs());
            console_write("\n");
            break;

        case CMD_ECHO:
            console_write(arguments);
            console_write("\n");
            break;

        case CMD_SELFTEST:
            console_write("Kernel heap test: ");
            console_write(heap_self_test() ? "PASS\n" : "FAIL\n");
            break;

        case CMD_UNKNOWN:
        default:
            if (*skip_spaces(line) == '\0') {
                break;
            }
            console_write("Unknown command. Type 'help'.\n");
            break;
    }
}
} // namespace

extern "C" void shell_init() {
    input_length = 0;
    input_line[0] = '\0';

    console_write("========================================\n");
    console_write("             VVFITT OS 0.1              \n");
    console_write("       Independent kernel console       \n");
    console_write("========================================\n");
    console_write("Type 'help' to list available commands.\n");
    print_prompt();
    console_write("VVFITT OS: shell ready\n");
}

extern "C" void shell_handle_char(char ch) {
    if (ch == '\r') {
        return;
    }

    if (ch == '\n') {
        console_put_char('\n');
        input_line[input_length] = '\0';
        execute_command(input_line);
        input_length = 0;
        input_line[0] = '\0';
        print_prompt();
        return;
    }

    if (ch == '\b') {
        if (input_length > 0) {
            --input_length;
            input_line[input_length] = '\0';
            console_put_char('\b');
        }
        return;
    }

    if (ch >= 32 && ch <= 126 && input_length < INPUT_CAPACITY - 1) {
        input_line[input_length++] = ch;
        input_line[input_length] = '\0';
        console_put_char(ch);
    }
}

extern "C" bool shell_self_test() {
    const char* args = nullptr;
    return parse_command("help", &args) == CMD_HELP &&
           parse_command("mem", &args) == CMD_MEM &&
           parse_command("selftest", &args) == CMD_SELFTEST &&
           parse_command("not-a-command", &args) == CMD_UNKNOWN;
}
