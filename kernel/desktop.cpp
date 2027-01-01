// VVFITT OS - lightweight framebuffer desktop and built-in applications.
#include "graphics.hpp"
#include "mouse.hpp"
#include "memory.hpp"
#include "heap.hpp"
#include "timer.hpp"
#include "tasks.hpp"

using u8 = unsigned char;
using u32 = unsigned int;

namespace {
enum App { APP_HOME, APP_TERMINAL, APP_ARCADE, APP_SYSTEM, APP_ABOUT };
enum Game { GAME_NONE, GAME_GUESS, GAME_DICE, GAME_COIN, GAME_MATRIX };

App active_app = APP_HOME;
Game active_game = GAME_NONE;
u32 screen_w = 800, screen_h = 600;
int pointer_x = 400, pointer_y = 300;

u8 last_buttons = 0;
u32 last_second = 0;
bool dirty = true;

constexpr u32 BG = 0x0D1729u;
constexpr u32 PANEL = 0x17243Au;
constexpr u32 PANEL_DARK = 0x111D30u;
constexpr u32 TITLE = 0x213653u;
constexpr u32 ACCENT = 0x55C7F2u;
constexpr u32 ACCENT2 = 0x70E0B2u;
constexpr u32 WHITE = 0xF1F5FAu;
constexpr u32 MUTED = 0xA8B7C9u;
constexpr u32 BORDER = 0x304762u;
constexpr u32 RED = 0xF27676u;
constexpr u32 YELLOW = 0xF6D477u;

char terminal_lines[14][74];
u32 terminal_count = 0;
char terminal_input[72];
u32 terminal_input_len = 0;
char arcade_message[72] = "CHOOSE A GAME TO BEGIN";
char guess_input[12];
u32 guess_input_len = 0;
u32 guess_secret = 0;
u32 guess_tries = 0;
u32 random_state = 0xA53C9E71u;

void copy_text(char* dst, u32 cap, const char* src) {
    if (cap == 0) return;
    u32 i = 0;
    if (src) while (src[i] && i + 1 < cap) { dst[i] = src[i]; ++i; }
    dst[i] = '\0';
}

bool equal_text(const char* a, const char* b) {
    if (!a || !b) return false;
    while (*a && *b) {
        char ca = *a, cb = *b;
        if (ca >= 'A' && ca <= 'Z') ca = static_cast<char>(ca + 32);
        if (cb >= 'A' && cb <= 'Z') cb = static_cast<char>(cb + 32);
        if (ca != cb) return false;
        ++a; ++b;
    }
    return *a == *b;
}

bool starts_with(const char* text, const char* prefix) {
    if (!text || !prefix) return false;
    while (*prefix) {
        char a = *text++, b = *prefix++;
        if (a >= 'A' && a <= 'Z') a = static_cast<char>(a + 32);
        if (b >= 'A' && b <= 'Z') b = static_cast<char>(b + 32);
        if (a != b) return false;
    }
    return true;
}

void append_number(char* dst, u32 cap, u32 value) {
    char digits[11];
    u32 n = 0;
    do { digits[n++] = static_cast<char>('0' + value % 10u); value /= 10u; }
    while (value && n < 10);
    u32 used = 0;
    while (used + 1 < cap && dst[used]) ++used;
    while (n && used + 1 < cap) dst[used++] = digits[--n];
    dst[used] = '\0';
}

u32 random_next() {
    random_state ^= timer_get_ticks() + tasks_total_runs() * 2654435761u;
    random_state = random_state * 1664525u + 1013904223u;
    random_state ^= random_state >> 13;
    if (!random_state) random_state = 0x1234567u;
    return random_state;
}

void terminal_add(const char* text) {
    if (!text) return;
    if (terminal_count >= 14) {
        for (u32 i = 1; i < 14; ++i) copy_text(terminal_lines[i - 1], 74, terminal_lines[i]);
        terminal_count = 13;
    }
    copy_text(terminal_lines[terminal_count++], 74, text);
}

void terminal_add_num(const char* label, u32 value, const char* suffix) {
    char line[74];
    copy_text(line, sizeof(line), label);
    append_number(line, sizeof(line), value);
    if (suffix) {
        u32 n = 0; while (n + 1 < sizeof(line) && line[n]) ++n;
        for (u32 i = 0; suffix[i] && n + 1 < sizeof(line); ++i) line[n++] = suffix[i];
        line[n] = '\0';
    }
    terminal_add(line);
}

void terminal_execute() {
    if (terminal_input_len == 0) return;
    terminal_add(terminal_input);
    if (equal_text(terminal_input, "help")) {
        terminal_add("HELP ABOUT STATUS MEM HEAP UPTIME");
        terminal_add("TASKS ARCADE DICE COIN MATRIX CLEAR");
        terminal_add("Use the dock to switch apps.");
    } else if (equal_text(terminal_input, "about")) {
        terminal_add("VVFITT OS 0.3 DESKTOP PREVIEW");
        terminal_add("32-BIT X86 / MULTIBOOT2 / C++");
    } else if (equal_text(terminal_input, "status")) {
        terminal_add("SYSTEM STATUS");
        terminal_add_num("FREE MEMORY ", memory_free_frames() * 4u, " KB");
        terminal_add_num("HEAP FREE ", heap_free_bytes(), " BYTES");
        terminal_add_num("UPTIME ", tasks_uptime_seconds(), " SECONDS");
        terminal_add_num("TIMER ", timer_get_ticks(), " TICKS");
    } else if (equal_text(terminal_input, "mem")) {
        terminal_add_num("FREE PHYSICAL MEMORY ", memory_free_frames() * 4u, " KB");
    } else if (equal_text(terminal_input, "heap")) {
        terminal_add_num("KERNEL HEAP FREE ", heap_free_bytes(), " BYTES");
    } else if (equal_text(terminal_input, "uptime")) {
        terminal_add_num("UPTIME ", tasks_uptime_seconds(), " SECONDS");
    } else if (equal_text(terminal_input, "tasks")) {
        terminal_add_num("KERNEL SERVICES ", tasks_count(), "");
        terminal_add_num("SERVICE DISPATCHES ", tasks_total_runs(), "");
    } else if (equal_text(terminal_input, "arcade")) {
        terminal_add("OPENING VVFITT ARCADE...");
        active_app = APP_ARCADE;
    } else if (equal_text(terminal_input, "dice")) {
        const u32 a = 1u + random_next() % 6u;
        const u32 b = 1u + random_next() % 6u;
        terminal_add_num("DICE TOTAL ", a + b, " (TWO DICE)");
    } else if (equal_text(terminal_input, "coin")) {
        terminal_add(random_next() & 1u ? "COIN: TAILS" : "COIN: HEADS");
    } else if (equal_text(terminal_input, "matrix")) {
        terminal_add("01010110 01010110 01000110 01001001");
        terminal_add("DIGITAL SIGNAL // VVFITT");
    } else if (starts_with(terminal_input, "echo ")) {
        terminal_add(terminal_input + 5);
    } else if (equal_text(terminal_input, "clear")) {
        terminal_count = 0;
        terminal_add("TERMINAL CLEARED.");
    } else {
        terminal_add("COMMAND NOT FOUND. TYPE HELP.");
    }
    terminal_input_len = 0;
    terminal_input[0] = '\0';
}

void draw_card(int x, int y, int w, int h, const char* title,
               const char* subtitle, const char* icon, u32 color) {
    gfx_rect(x, y, w, h, BORDER);
    gfx_rect(x + 1, y + 1, w - 2, h - 2, PANEL);
    gfx_rect(x + 12, y + 14, 42, 42, color);
    gfx_text(x + 22, y + 31, icon, BG, 2);
    gfx_text(x + 12, y + 72, title, WHITE, 1);
    gfx_text(x + 12, y + 91, subtitle, MUTED, 1);
}

int win_x() { return screen_w > 760 ? static_cast<int>((screen_w - 700u) / 2u) : 12; }
int win_y() { return 58; }
int win_w() { return screen_w > 760 ? 700 : static_cast<int>(screen_w) - 24; }
int win_h() { return screen_h > 560 ? static_cast<int>(screen_h) - 126 : static_cast<int>(screen_h) - 80; }

void draw_window_shell(const char* title) {
    const int x = win_x(), y = win_y(), w = win_w(), h = win_h();
    gfx_rect(x - 2, y - 2, w + 4, h + 4, 0x050A12u);
    gfx_rect(x, y, w, h, PANEL_DARK);
    gfx_rect(x, y, w, 34, TITLE);
    gfx_text(x + 14, y + 13, title, WHITE, 1);
    gfx_rect(x + w - 28, y + 7, 18, 18, RED);
    gfx_text(x + w - 23, y + 12, "X", BG, 1);
    gfx_rect(x + 1, y + 35, w - 2, h - 36, PANEL_DARK);
}

void draw_home() {
    gfx_clear(BG);
    // Soft diagonal bands make the desktop feel less like a diagnostic screen.
    for (u32 y = 40; y < screen_h; y += 80)
        gfx_rect(0, static_cast<int>(y), static_cast<int>(screen_w), 1, 0x15263Du);
    gfx_rect(0, 0, static_cast<int>(screen_w), 38, PANEL_DARK);
    gfx_text(22, 15, "VVFITT OS", ACCENT, 1);
    gfx_text(142, 15, "DESKTOP PREVIEW 0.3", MUTED, 1);
    gfx_text(static_cast<int>(screen_w) - 178, 15, "SYSTEM ONLINE", ACCENT2, 1);

    gfx_text(38, 76, "WELCOME TO VVFITT", WHITE, 2);
    gfx_text(38, 98, "YOUR EXPERIMENTAL DESKTOP SPACE", MUTED, 1);

    const int gap = 14;
    const int left = 30;
    const int card_w = (static_cast<int>(screen_w) - 2 * left - 3 * gap) / 4;
    const int card_y = 150;
    const int card_h = 150;
    draw_card(left, card_y, card_w, card_h, "TERMINAL", "COMMAND CENTER", "T", 0x236A8Bu);
    draw_card(left + card_w + gap, card_y, card_w, card_h, "ARCADE", "BUILT IN GAMES", "A", 0x347B66u);
    draw_card(left + 2 * (card_w + gap), card_y, card_w, card_h, "SYSTEM", "LIVE MONITOR", "S", 0x6A5B9Au);
    draw_card(left + 3 * (card_w + gap), card_y, card_w, card_h, "ABOUT", "VVFITT PROJECT", "i", 0x8A6940u);

    gfx_text(38, 350, "QUICK START", ACCENT, 1);
    gfx_text(38, 374, "CLICK AN APP ABOVE OR USE KEYBOARD SHORTCUTS", WHITE, 1);
    gfx_text(38, 398, "T  TERMINAL       A  ARCADE       S  SYSTEM       I  ABOUT", MUTED, 1);

    const int dock_y = static_cast<int>(screen_h) - 50;
    gfx_rect(0, dock_y, static_cast<int>(screen_w), 50, PANEL_DARK);
    gfx_rect(0, dock_y, static_cast<int>(screen_w), 1, BORDER);
    gfx_text(22, dock_y + 20, "START", ACCENT, 1);
    gfx_text(116, dock_y + 20, "TERMINAL", WHITE, 1);
    gfx_text(235, dock_y + 20, "ARCADE", WHITE, 1);
    gfx_text(330, dock_y + 20, "SYSTEM", WHITE, 1);
    gfx_text(430, dock_y + 20, "ABOUT", WHITE, 1);
    gfx_text(static_cast<int>(screen_w) - 150, dock_y + 20, "VVFITT OS 0.3", MUTED, 1);
}

void draw_terminal() {
    draw_window_shell("VVFITT TERMINAL");
    const int x = win_x() + 18, y = win_y() + 54;
    gfx_text(x, y, "KERNEL CONSOLE / TYPE HELP FOR COMMANDS", ACCENT2, 1);
    for (u32 i = 0; i < terminal_count; ++i)
        gfx_text(x, y + 26 + static_cast<int>(i) * 20, terminal_lines[i], WHITE, 1);
    gfx_rect(x - 4, win_y() + win_h() - 47, win_w() - 28, 1, BORDER);
    gfx_text(x, win_y() + win_h() - 31, "VVFITT>", ACCENT, 1);
    gfx_text(x + 54, win_y() + win_h() - 31, terminal_input, WHITE, 1);
    gfx_rect(x + 54 + static_cast<int>(terminal_input_len) * 6, win_y() + win_h() - 31,
             5, 8, ACCENT);
}

void draw_arcade() {
    draw_window_shell("VVFITT ARCADE");
    const int x = win_x() + 24, y = win_y() + 62;
    gfx_text(x, y, "CHOOSE YOUR NEXT CHALLENGE", ACCENT2, 1);
    const int w = (win_w() - 68) / 2;
    draw_card(x, y + 34, w, 112, "NUMBER HUNT", "GUESS 1 TO 50", "?", 0x236A8Bu);
    draw_card(x + w + 12, y + 34, w, 112, "DICE ROLL", "ROLL TWO DICE", "D", 0x347B66u);
    draw_card(x, y + 158, w, 112, "COIN FLIP", "HEADS OR TAILS", "C", 0x6A5B9Au);
    draw_card(x + w + 12, y + 158, w, 112, "MATRIX", "DIGITAL RAIN", "M", 0x8A6940u);
    gfx_text(x, y + 292, arcade_message, YELLOW, 1);
    if (active_game == GAME_GUESS) {
        gfx_text(x, y + 322, "ENTER A NUMBER FROM 1 TO 50 THEN PRESS ENTER", WHITE, 1);
        gfx_text(x, y + 344, "GUESS:", ACCENT, 1);
        gfx_text(x + 48, y + 344, guess_input, WHITE, 1);
        gfx_text(x, y + 366, "ESC CANCELS THE CURRENT GAME", MUTED, 1);
    }
}

void draw_system() {
    draw_window_shell("SYSTEM MONITOR");
    const int x = win_x() + 24, y = win_y() + 62;
    gfx_text(x, y, "VVFITT OS 0.3 / LIVE KERNEL TELEMETRY", ACCENT2, 1);
    gfx_rect(x, y + 30, win_w() - 48, 1, BORDER);
    gfx_text(x, y + 52, "ARCHITECTURE", MUTED, 1);
    gfx_text(x + 190, y + 52, "32-BIT X86", WHITE, 1);
    gfx_text(x, y + 82, "FRAMEBUFFER", MUTED, 1);
    gfx_text(x + 190, y + 82, "GRAPHICS MODE", WHITE, 1);
    gfx_text(x, y + 112, "RESOLUTION", MUTED, 1);
    gfx_text(x + 190, y + 112, "800 X 600 OR GRUB MODE", WHITE, 1);
    gfx_text(x, y + 152, "FREE PHYSICAL MEMORY", MUTED, 1);
    gfx_text(x + 190, y + 152, "                ", WHITE, 1);
    char mem[24] = {};
    append_number(mem, sizeof(mem), memory_free_frames() * 4u);
    gfx_text(x + 190, y + 152, mem, ACCENT, 1);
    gfx_text(x + 250, y + 152, "KB", MUTED, 1);
    gfx_text(x, y + 182, "KERNEL HEAP FREE", MUTED, 1);
    char heap[24] = {};
    append_number(heap, sizeof(heap), heap_free_bytes());
    gfx_text(x + 190, y + 182, heap, ACCENT, 1);
    gfx_text(x + 250, y + 182, "BYTES", MUTED, 1);
    gfx_text(x, y + 212, "UPTIME SECONDS", MUTED, 1);
    char uptime[24] = {};
    append_number(uptime, sizeof(uptime), tasks_uptime_seconds());
    gfx_text(x + 190, y + 212, uptime, ACCENT, 1);
    gfx_text(x, y + 242, "COOPERATIVE SERVICES", MUTED, 1);
    char tasks[24] = {};
    append_number(tasks, sizeof(tasks), tasks_count());
    gfx_text(x + 190, y + 242, tasks, ACCENT, 1);
    gfx_text(x, y + 292, "STATUS: RUNNING IN QEMU VIRTUAL MACHINE", ACCENT2, 1);
    gfx_text(x, y + 316, "NO DISK, NETWORK OR USER PROCESS SUPPORT YET", YELLOW, 1);
}

void draw_about() {
    draw_window_shell("ABOUT VVFITT OS");
    const int x = win_x() + 24, y = win_y() + 70;
    gfx_text(x, y, "VVFITT OS", ACCENT, 3);
    gfx_text(x, y + 70, "INDEPENDENT 32-BIT X86 KERNEL", WHITE, 1);
    gfx_text(x, y + 100, "BUILT WITH C++ C AND X86 ASSEMBLY", MUTED, 1);
    gfx_text(x, y + 144, "CURRENT MILESTONE: DESKTOP PREVIEW 0.3", ACCENT2, 1);
    gfx_text(x, y + 190, "WHAT WORKS", YELLOW, 1);
    gfx_text(x, y + 218, "MULTIBOOT2 BOOT AND FRAMEBUFFER GRAPHICS", WHITE, 1);
    gfx_text(x, y + 244, "KERNEL MEMORY AND HEAP ALLOCATORS", WHITE, 1);
    gfx_text(x, y + 270, "IDT PIC PIT AND PS2 KEYBOARD", WHITE, 1);
    gfx_text(x, y + 296, "DESKTOP WINDOWS TERMINAL AND ARCADE", WHITE, 1);
    gfx_text(x, y + 340, "EXPERIMENTAL: NOT FOR BARE-METAL INSTALLATION", RED, 1);
}

constexpr int POINTER_WIDTH = 9;
constexpr int POINTER_HEIGHT = 14;
u32 pointer_background[POINTER_WIDTH * POINTER_HEIGHT];
int saved_pointer_x = -1;
int saved_pointer_y = -1;
bool pointer_visible = false;

void draw_pointer_shape() {
    const int x = pointer_x, y = pointer_y;
    for (int row = 0; row < 13; ++row) {
        const int span = row < 8 ? row + 1 : (row < 11 ? 8 : 5);
        gfx_rect(x + 1, y + row + 1, span, 1, 0x050A12u);
        gfx_rect(x, y + row, span, 1, WHITE);
    }
}

void restore_pointer_background() {
    if (!pointer_visible) return;
    for (int row = 0; row < POINTER_HEIGHT; ++row) {
        for (int col = 0; col < POINTER_WIDTH; ++col) {
            gfx_pixel(saved_pointer_x + col, saved_pointer_y + row,
                      pointer_background[row * POINTER_WIDTH + col]);
        }
    }
    pointer_visible = false;
}

void draw_pointer_saved() {
    saved_pointer_x = pointer_x;
    saved_pointer_y = pointer_y;
    for (int row = 0; row < POINTER_HEIGHT; ++row) {
        for (int col = 0; col < POINTER_WIDTH; ++col) {
            pointer_background[row * POINTER_WIDTH + col] =
                gfx_get_pixel(saved_pointer_x + col, saved_pointer_y + row);
        }
    }
    draw_pointer_shape();
    pointer_visible = true;
}

void draw_desktop() {
    if (active_app == APP_HOME) draw_home();
    else if (active_app == APP_TERMINAL) draw_terminal();
    else if (active_app == APP_ARCADE) draw_arcade();
    else if (active_app == APP_SYSTEM) draw_system();
    else draw_about();
    pointer_visible = false;
    draw_pointer_saved();
    dirty = false;
}

void open_app(App app) {
    active_app = app;
    active_game = GAME_NONE;
    dirty = true;
    if (app == APP_TERMINAL && terminal_count == 0) {
        terminal_add("VVFITT TERMINAL READY.");
        terminal_add("TYPE HELP TO SEE COMMANDS.");
    }
    if (app == APP_ARCADE) copy_text(arcade_message, sizeof(arcade_message), "CHOOSE A GAME TO BEGIN");
}

bool in_rect(int x, int y, int rx, int ry, int rw, int rh) {
    return x >= rx && y >= ry && x < rx + rw && y < ry + rh;
}

void start_guess() {
    active_game = GAME_GUESS;
    guess_secret = 1u + random_next() % 50u;
    guess_tries = 6;
    guess_input_len = 0;
    guess_input[0] = '\0';
    copy_text(arcade_message, sizeof(arcade_message), "NUMBER HUNT: YOU HAVE 6 TRIES");
    dirty = true;
}

void arcade_click(int x, int y) {
    const int base_x = win_x() + 24, base_y = win_y() + 62;
    const int card_w = (win_w() - 68) / 2;
    if (in_rect(x, y, base_x, base_y + 34, card_w, 112)) {
        start_guess();
    } else if (in_rect(x, y, base_x + card_w + 12, base_y + 34, card_w, 112)) {
        const u32 a = 1u + random_next() % 6u;
        const u32 b = 1u + random_next() % 6u;
        char msg[72] = "DICE: ";
        append_number(msg, sizeof(msg), a);
        u32 n = 0; while (n + 1 < sizeof(msg) && msg[n]) ++n;
        const char mid[] = " + ";
        for (u32 i = 0; mid[i] && n + 1 < sizeof(msg); ++i) msg[n++] = mid[i];
        msg[n] = '\0';
        append_number(msg, sizeof(msg), b);
        const char tail[] = " = ";
        for (u32 i = 0; tail[i] && n + 1 < sizeof(msg); ++i) msg[n++] = tail[i];
        msg[n] = '\0';
        append_number(msg, sizeof(msg), a + b);
        copy_text(arcade_message, sizeof(arcade_message), msg);
    } else if (in_rect(x, y, base_x, base_y + 158, card_w, 112)) {
        copy_text(arcade_message, sizeof(arcade_message), random_next() & 1u ? "COIN FLIP: TAILS" : "COIN FLIP: HEADS");
    } else if (in_rect(x, y, base_x + card_w + 12, base_y + 158, card_w, 112)) {
        active_game = GAME_MATRIX;
        copy_text(arcade_message, sizeof(arcade_message), "01010110 01010110 // DIGITAL SIGNAL");
    }
    dirty = true;
}

void guess_submit() {
    if (guess_input_len == 0) return;
    u32 value = 0;
    for (u32 i = 0; i < guess_input_len; ++i) {
        if (guess_input[i] < '0' || guess_input[i] > '9') return;
        value = value * 10u + static_cast<u32>(guess_input[i] - '0');
    }
    guess_input_len = 0;
    guess_input[0] = '\0';
    if (value < 1 || value > 50) {
        copy_text(arcade_message, sizeof(arcade_message), "ENTER A NUMBER FROM 1 TO 50");
    } else if (value == guess_secret) {
        copy_text(arcade_message, sizeof(arcade_message), "JACKPOT! YOU FOUND THE NUMBER!");
        active_game = GAME_NONE;
    } else {
        if (guess_tries > 0) --guess_tries;
        if (guess_tries == 0) {
            copy_text(arcade_message, sizeof(arcade_message), "GAME OVER. TRY AGAIN!");
            active_game = GAME_NONE;
        } else {
            copy_text(arcade_message, sizeof(arcade_message), value < guess_secret ? "TOO LOW. TRY AGAIN." : "TOO HIGH. TRY AGAIN.");
        }
    }
    dirty = true;
}

void handle_click(int x, int y) {
    if (active_app == APP_HOME) {
        const int left = 30, gap = 14;
        const int card_w = (static_cast<int>(screen_w) - 60 - 3 * gap) / 4;
        const int card_y = 150;
        if (in_rect(x, y, left, card_y, card_w, 150)) open_app(APP_TERMINAL);
        else if (in_rect(x, y, left + card_w + gap, card_y, card_w, 150)) open_app(APP_ARCADE);
        else if (in_rect(x, y, left + 2 * (card_w + gap), card_y, card_w, 150)) open_app(APP_SYSTEM);
        else if (in_rect(x, y, left + 3 * (card_w + gap), card_y, card_w, 150)) open_app(APP_ABOUT);
    } else {
        const int x0 = win_x(), y0 = win_y(), w = win_w();
        if (in_rect(x, y, x0 + w - 34, y0 + 3, 30, 28)) {
            open_app(APP_HOME);
        } else if (active_app == APP_ARCADE) {
            arcade_click(x, y);
        }
    }
    // Dock shortcuts.
    const int dock_y = static_cast<int>(screen_h) - 50;
    if (y >= dock_y) {
        if (x < 100) open_app(APP_HOME);
        else if (x < 220) open_app(APP_TERMINAL);
        else if (x < 315) open_app(APP_ARCADE);
        else if (x < 415) open_app(APP_SYSTEM);
        else if (x < 510) open_app(APP_ABOUT);
    }
    dirty = true;
}

void terminal_key(char ch) {
    if (ch == 27) { open_app(APP_HOME); return; }
    if (ch == '\b') {
        if (terminal_input_len) terminal_input[--terminal_input_len] = '\0';
        dirty = true; return;
    }
    if (ch == '\n') { terminal_execute(); dirty = true; return; }
    if (ch >= 32 && ch <= 126 && terminal_input_len + 1 < sizeof(terminal_input)) {
        terminal_input[terminal_input_len++] = ch;
        terminal_input[terminal_input_len] = '\0';
        dirty = true;
    }
}

void arcade_key(char ch) {
    if (ch == 27) { active_game = GAME_NONE; dirty = true; return; }
    if (active_game != GAME_GUESS) return;
    if (ch == '\b') {
        if (guess_input_len) guess_input[--guess_input_len] = '\0';
    } else if (ch == '\n') {
        guess_submit();
    } else if (ch >= '0' && ch <= '9' && guess_input_len + 1 < sizeof(guess_input)) {
        guess_input[guess_input_len++] = ch;
        guess_input[guess_input_len] = '\0';
    }
    dirty = true;
}
} // namespace

extern "C" bool desktop_init(u32 multiboot_info) {
    if (!graphics_init(multiboot_info)) return false;
    screen_w = graphics_width();
    screen_h = graphics_height();
    pointer_x = static_cast<int>(screen_w / 2u);
    pointer_y = static_cast<int>(screen_h / 2u);
    last_buttons = 0;
    last_second = 0;
    active_app = APP_HOME;
    active_game = GAME_NONE;
    terminal_count = 0;
    terminal_input_len = 0;
    terminal_input[0] = '\0';
    dirty = true;
    draw_desktop();
    return true;
}

extern "C" void desktop_start() {
    if (!graphics_ready()) return;
    open_app(APP_HOME);
    draw_desktop();
}

extern "C" void desktop_handle_key(char key) {
    if (!graphics_ready()) return;
    if (active_app == APP_TERMINAL) {
        terminal_key(key);
        return;
    }
    if (active_app == APP_ARCADE) {
        arcade_key(key);
        return;
    }
    if (key == 27) { open_app(APP_HOME); return; }
    if (key == 't' || key == 'T') open_app(APP_TERMINAL);
    else if (key == 'a' || key == 'A') open_app(APP_ARCADE);
    else if (key == 's' || key == 'S') open_app(APP_SYSTEM);
    else if (key == 'i' || key == 'I') open_app(APP_ABOUT);
    else if (key == '\n') open_app(APP_HOME);
}

extern "C" void desktop_update() {
    if (!graphics_ready()) return;
    int x = pointer_x, y = pointer_y;
    u8 buttons = 0;
    mouse_get_state(&x, &y, &buttons);
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= static_cast<int>(screen_w)) x = static_cast<int>(screen_w) - 1;
    if (y >= static_cast<int>(screen_h)) y = static_cast<int>(screen_h) - 1;
    const bool pointer_moved = x != pointer_x || y != pointer_y;
    pointer_x = x;
    pointer_y = y;

    if ((buttons & 1u) && !(last_buttons & 1u)) handle_click(pointer_x, pointer_y);
    last_buttons = buttons;

    const u32 now = tasks_uptime_seconds();
    if (now != last_second) { last_second = now; if (active_app == APP_SYSTEM) dirty = true; }
    if (dirty) {
        // Redraw the application only when its contents change.
        draw_desktop();
    } else if (pointer_moved) {
        // Restore and redraw only the tiny cursor rectangle on mouse movement.
        restore_pointer_background();
        draw_pointer_saved();
    }
}

extern "C" bool desktop_self_test() {
    return graphics_ready() && screen_w >= 640u && screen_h >= 400u &&
           active_app == APP_HOME && terminal_input_len < sizeof(terminal_input);
}
