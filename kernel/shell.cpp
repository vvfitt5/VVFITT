// VVFITT OS - interactive kernel shell with a small built-in arcade.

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

bool guess_active = false;
u32 guess_secret = 0;
u32 guess_attempts_left = 0;
u32 rng_state = 0x9E3779B9u;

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
    CMD_SELFTEST,
    CMD_ARCADE,
    CMD_GUESS,
    CMD_DICE,
    CMD_COIN,
    CMD_STATUS,
    CMD_MATRIX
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
    if (token_equal(start, length, "arcade") || token_equal(start, length, "games")) return CMD_ARCADE;
    if (token_equal(start, length, "guess")) return CMD_GUESS;
    if (token_equal(start, length, "dice")) return CMD_DICE;
    if (token_equal(start, length, "coin")) return CMD_COIN;
    if (token_equal(start, length, "status")) return CMD_STATUS;
    if (token_equal(start, length, "matrix")) return CMD_MATRIX;
    return CMD_UNKNOWN;
}

void seed_random() {
    rng_state ^= timer_get_ticks() * 747796405u;
    rng_state ^= tasks_total_runs() * 2891336453u;
    rng_state ^= reinterpret_cast<u32>(&rng_state);
    if (rng_state == 0) {
        rng_state = 0xA341316Cu;
    }
}

u32 random_u32() {
    // Xorshift32: suitable for toy games, never for security or cryptography.
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    rng_state ^= timer_get_ticks() + 0x9E3779B9u;
    if (rng_state == 0) {
        rng_state = 0xA341316Cu;
    }
    return rng_state;
}

u32 random_range(u32 limit) {
    return limit == 0 ? 0 : random_u32() % limit;
}

bool parse_decimal(const char* text, u32* value) {
    if (text == nullptr || value == nullptr) {
        return false;
    }

    text = skip_spaces(text);
    if (*text == '\0') {
        return false;
    }

    u32 result = 0;
    while (*text >= '0' && *text <= '9') {
        const u32 digit = static_cast<u32>(*text - '0');
        if (result > (0xFFFFFFFFu - digit) / 10u) {
            return false;
        }
        result = result * 10u + digit;
        ++text;
    }

    if (*skip_spaces(text) != '\0') {
        return false;
    }

    *value = result;
    return true;
}

void print_prompt() {
    console_write(guess_active ? "guess> " : "vvfitt> ");
}

void print_help() {
    console_write("VVFITT OS 0.2 - COMMANDS\n");
    console_write("  help      show command list\n");
    console_write("  arcade    open the built-in game menu\n");
    console_write("  guess     play number guessing (1-50)\n");
    console_write("  dice      roll two six-sided dice\n");
    console_write("  coin      flip a coin\n");
    console_write("  matrix    show the Matrix terminal screen\n");
    console_write("  status    system dashboard\n");
    console_write("  about     system information\n");
    console_write("  version   kernel version\n");
    console_write("  clear     clear the screen\n");
    console_write("  mem       physical memory status\n");
    console_write("  heap      kernel heap status\n");
    console_write("  uptime    system uptime\n");
    console_write("  tasks     kernel service scheduler\n");
    console_write("  echo TEXT print text\n");
    console_write("  selftest  run kernel checks\n");
}

void print_arcade() {
    console_write("\n+----------------------------------------+\n");
    console_write("|           VVFITT ARCADE 0.2            |\n");
    console_write("+----------------------------------------+\n");
    console_write("|  guess  - find the secret number       |\n");
    console_write("|  dice   - roll two dice                |\n");
    console_write("|  coin   - flip heads or tails          |\n");
    console_write("|  matrix - enter the digital rain       |\n");
    console_write("+----------------------------------------+\n");
    console_write("Choose a game by typing its command.\n\n");
}

void print_status() {
    console_write("\n+----------------------------------------+\n");
    console_write("|            VVFITT SYSTEM STATUS        |\n");
    console_write("+----------------------------------------+\n");
    console_write("| Kernel: 0.2.0-arcade                   |\n");
    console_write("| Architecture: x86 32-bit               |\n");
    console_write("| Boot: GRUB / Multiboot2                |\n");
    console_write("+----------------------------------------+\n");
    console_write("Free physical memory: ");
    console_write_u32(memory_free_frames() * 4u);
    console_write(" KiB\n");
    console_write("Kernel heap free:     ");
    console_write_u32(heap_free_bytes());
    console_write(" bytes\n");
    console_write("Uptime:               ");
    console_write_u32(tasks_uptime_seconds());
    console_write(" seconds\n");
    console_write("Timer ticks:          ");
    console_write_u32(timer_get_ticks());
    console_write("\nKernel services:      ");
    console_write_u32(tasks_count());
    console_write("\nService dispatches:   ");
    console_write_u32(tasks_total_runs());
    console_write("\n\n");
    console_write("Note: early kernel build; no GUI or disk/network driver yet.\n");
}

void print_matrix() {
    console_write("\n");
    console_write("  +-------------------------------------- +\n");
    console_write("  | V V F I T T  //  DIGITAL SIGNAL       |\n");
    console_write("  +---------------------------------------+\n");
    console_write("  | 01010110 01010110 01000110 01001001   |\n");
    console_write("  | 01010100 01010100 01001111 01010011   |\n");
    console_write("  | 00110001 00110000 00110001 00110001   |\n");
    console_write("  | 10100101 01011010 11001010 01100101   |\n");
    console_write("  +---------------------------------------+\n");
    console_write("  SYSTEM ONLINE // YOU ARE IN THE MATRIX\n\n");
}

void start_guess_game() {
    seed_random();
    guess_secret = 1u + random_range(50u);
    guess_attempts_left = 6;
    guess_active = true;
    input_length = 0;
    input_line[0] = '\0';

    console_write("\nVVFITT ARCADE: NUMBER HUNT\n");
    console_write("I picked a number from 1 to 50.\n");
    console_write("You have 6 attempts. Type 'quit' to leave.\n");
    console_write("guess> ");
}

void handle_guess_line() {
    if (token_equal(input_line, input_length, "quit")) {
        guess_active = false;
        console_write("Game closed. Nice try!\n");
        return;
    }

    u32 guess = 0;
    if (!parse_decimal(input_line, &guess) || guess < 1 || guess > 50) {
        console_write("Enter a whole number from 1 to 50, or type quit.\n");
        return;
    }

    if (guess == guess_secret) {
        console_write("+++ JACKPOT! Correct number: ");
        console_write_u32(guess_secret);
        console_write(" +++\n");
        console_write("You won VVFITT Arcade!\n");
        guess_active = false;
        return;
    }

    --guess_attempts_left;
    if (guess_attempts_left == 0) {
        console_write("GAME OVER. The secret number was ");
        console_write_u32(guess_secret);
        console_write(".\n");
        guess_active = false;
        return;
    }

    console_write(guess < guess_secret ? "Too LOW. " : "Too HIGH. ");
    console_write("Attempts left: ");
    console_write_u32(guess_attempts_left);
    console_write("\n");
}

void execute_command(const char* line) {
    const char* arguments = nullptr;
    const Command command = parse_command(line, &arguments);

    switch (command) {
        case CMD_HELP:
            print_help();
            break;

        case CMD_ARCADE:
            print_arcade();
            break;

        case CMD_GUESS:
            start_guess_game();
            return;

        case CMD_DICE: {
            seed_random();
            const u32 first = 1u + random_range(6u);
            const u32 second = 1u + random_range(6u);
            console_write("DICE ROLL: [");
            console_write_u32(first);
            console_write("] + [");
            console_write_u32(second);
            console_write("] = ");
            console_write_u32(first + second);
            console_write("\n");
            break;
        }

        case CMD_COIN:
            seed_random();
            console_write("COIN FLIP: ");
            console_write(random_range(2u) == 0 ? "HEADS!\n" : "TAILS!\n");
            break;

        case CMD_STATUS:
            print_status();
            break;

        case CMD_MATRIX:
            print_matrix();
            break;

        case CMD_ABOUT:
            console_write("VVFITT OS - independent 32-bit x86 kernel.\n");
            console_write("Boot: GRUB / Multiboot2. Language: C++ and Assembly.\n");
            console_write("Built-in arcade: number hunt, dice and coin flip.\n");
            break;

        case CMD_VERSION:
            console_write("VVFITT OS 0.2.0-arcade\n");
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
            console_write("Shell parser test: ");
            console_write(shell_self_test() ? "PASS\n" : "FAIL\n");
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

void reset_input() {
    input_length = 0;
    input_line[0] = '\0';
}
} // namespace

extern "C" void shell_init() {
    reset_input();
    guess_active = false;
    seed_random();

    console_write("========================================\n");
    console_write("             VVFITT OS 0.2              \n");
    console_write("          ARCADE EDITION                \n");
    console_write("========================================\n");
    console_write("Kernel console ready. Type 'arcade' for games.\n");
    console_write("Type 'help' to list all commands.\n");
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

        if (guess_active) {
            handle_guess_line();
        } else {
            execute_command(input_line);
        }

        reset_input();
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
        // The game only accepts numeric guesses or the word "quit".
        if (guess_active &&
            !((ch >= '0' && ch <= '9') || ch == 'q' || ch == 'u' || ch == 'i' || ch == 't')) {
            return;
        }
        input_line[input_length++] = ch;
        input_line[input_length] = '\0';
        console_put_char(ch);
    }
}

extern "C" bool shell_self_test() {
    const char* args = nullptr;
    u32 parsed = 0;
    return parse_command("help", &args) == CMD_HELP &&
           parse_command("mem", &args) == CMD_MEM &&
           parse_command("selftest", &args) == CMD_SELFTEST &&
           parse_command("arcade", &args) == CMD_ARCADE &&
           parse_command("guess", &args) == CMD_GUESS &&
           parse_command("dice", &args) == CMD_DICE &&
           parse_command("coin", &args) == CMD_COIN &&
           parse_command("status", &args) == CMD_STATUS &&
           parse_command("not-a-command", &args) == CMD_UNKNOWN &&
           parse_decimal("42", &parsed) && parsed == 42u &&
           parse_decimal(" 7 ", &parsed) && parsed == 7u &&
           !parse_decimal("5x", &parsed) &&
           !parse_decimal("4294967296", &parsed);
}
