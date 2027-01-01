// VVFITT OS - Multiboot2 linear framebuffer and tiny built-in bitmap font.
using u8 = unsigned char;
using u32 = unsigned int;
using u64 = unsigned long long;
extern "C" void gfx_clear(u32 color);

namespace {
volatile u8* framebuffer = nullptr;
u32 fb_width = 0;
u32 fb_height = 0;
u32 fb_pitch = 0;
u32 fb_bpp = 0;
u8 red_pos = 16, red_size = 8;
u8 green_pos = 8, green_size = 8;
u8 blue_pos = 0, blue_size = 8;
bool ready = false;

u32 read_u32(const volatile u8* p) {
    return static_cast<u32>(p[0]) |
           (static_cast<u32>(p[1]) << 8) |
           (static_cast<u32>(p[2]) << 16) |
           (static_cast<u32>(p[3]) << 24);
}

u64 read_u64(const volatile u8* p) {
    return static_cast<u64>(read_u32(p)) |
           (static_cast<u64>(read_u32(p + 4)) << 32);
}

u32 channel(u8 value, u8 bits, u8 shift) {
    if (bits == 0 || bits > 8 || shift >= 32) return 0;
    const u32 max_value = (1u << bits) - 1u;
    return ((static_cast<u32>(value) * max_value / 255u) & max_value) << shift;
}

u32 pack_rgb(u32 color) {
    const u8 r = static_cast<u8>((color >> 16) & 0xFFu);
    const u8 g = static_cast<u8>((color >> 8) & 0xFFu);
    const u8 b = static_cast<u8>(color & 0xFFu);
    return channel(r, red_size, red_pos) |
           channel(g, green_size, green_pos) |
           channel(b, blue_size, blue_pos);
}

void pixel_packed_unchecked(int x, int y, u32 packed) {
    volatile u8* p = framebuffer + static_cast<u32>(y) * fb_pitch +
                     static_cast<u32>(x) * (fb_bpp / 8u);
    p[0] = static_cast<u8>(packed & 0xFFu);
    p[1] = static_cast<u8>((packed >> 8) & 0xFFu);
    p[2] = static_cast<u8>((packed >> 16) & 0xFFu);
    if (fb_bpp == 32) p[3] = static_cast<u8>((packed >> 24) & 0xFFu);
}

void pixel_unchecked(int x, int y, u32 color) {
    pixel_packed_unchecked(x, y, pack_rgb(color));
}

u8 unpack_channel(u32 packed, u8 bits, u8 shift) {
    if (bits == 0 || bits > 8 || shift >= 32) return 0;
    const u32 max_value = (1u << bits) - 1u;
    const u32 value = (packed >> shift) & max_value;
    return static_cast<u8>(value * 255u / max_value);
}

// 5x7 uppercase bitmap font: A-Z, 0-9 and common UI punctuation.
const u8 font[36][7] = {
    {14,17,17,31,17,17,17}, {30,17,17,30,17,17,30},
    {14,17,16,16,16,17,14}, {30,17,17,17,17,17,30},
    {31,16,16,30,16,16,31}, {31,16,16,30,16,16,16},
    {14,17,16,23,17,17,15}, {17,17,17,31,17,17,17},
    {14,4,4,4,4,4,14}, {7,2,2,2,18,18,12},
    {17,18,20,24,20,18,17}, {16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17}, {17,25,21,19,17,17,17},
    {14,17,17,17,17,17,14}, {30,17,17,30,16,16,16},
    {14,17,17,17,21,18,13}, {30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30}, {31,4,4,4,4,4,4},
    {17,17,17,17,17,17,14}, {17,17,17,17,17,10,4},
    {17,17,17,21,21,21,10}, {17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4}, {31,1,2,4,8,16,31},
    {14,17,19,21,25,17,14}, {4,12,4,4,4,4,14},
    {14,17,1,2,4,8,31}, {30,1,1,14,1,1,30},
    {2,6,10,18,31,2,2}, {31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14}, {31,1,2,4,8,8,8},
    {14,17,17,14,17,17,14}, {14,17,17,15,1,1,14}
};

const u8* glyph(char ch) {
    if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - 'a' + 'A');
    if (ch >= 'A' && ch <= 'Z') return font[ch - 'A'];
    if (ch >= '0' && ch <= '9') return font[26 + ch - '0'];
    static const u8 blank[7] = {0,0,0,0,0,0,0};
    static const u8 space[7] = {0,0,0,0,0,0,0};
    static const u8 dash[7] = {0,0,0,31,0,0,0};
    static const u8 underscore[7] = {0,0,0,0,0,0,31};
    static const u8 period[7] = {0,0,0,0,0,12,12};
    static const u8 colon[7] = {0,12,12,0,12,12,0};
    static const u8 slash[7] = {1,2,2,4,8,8,16};
    static const u8 exclaim[7] = {4,4,4,4,4,0,4};
    static const u8 question[7] = {14,17,1,2,4,0,4};
    static const u8 plus[7] = {0,4,4,31,4,4,0};
    static const u8 equals[7] = {0,0,31,0,31,0,0};
    static const u8 left[7] = {2,4,8,8,8,4,2};
    static const u8 right[7] = {8,4,2,2,2,4,8};
    static const u8 star[7] = {0,21,14,31,14,21,0};
    static const u8 hash[7] = {10,31,10,10,31,10,0};
    static const u8 at[7] = {14,17,23,21,23,16,14};
    static const u8 percent[7] = {25,25,2,4,8,19,19};
    static const u8 comma[7] = {0,0,0,0,4,4,8};
    static const u8 arrow[7] = {4,2,31,2,4,0,0};
    switch (ch) {
        case ' ': return space; case '-': return dash; case '_': return underscore;
        case '.': return period; case ':': return colon; case '/': return slash;
        case '!': return exclaim; case '?': return question; case '+': return plus;
        case '=': return equals; case '(': return left; case ')': return right;
        case '*': return star; case '#': return hash; case '@': return at;
        case '%': return percent; case ',': return comma; case '>': return arrow;
        default: return blank;
    }
}
} // namespace

extern "C" bool graphics_init(u32 multiboot_info) {
    ready = false;
    if (multiboot_info == 0) return false;

    const volatile u8* info = reinterpret_cast<const volatile u8*>(multiboot_info);
    const u32 total_size = read_u32(info);
    if (total_size < 16u || total_size > 1024u * 1024u) return false;

    u32 offset = 8;
    while (offset + 8u <= total_size) {
        const volatile u8* tag = info + offset;
        const u32 type = read_u32(tag);
        const u32 size = read_u32(tag + 4);
        if (size < 8u || offset + size > total_size) break;

        if (type == 8u && size >= 38u) {
            const u64 address = read_u64(tag + 8);
            const u32 pitch = read_u32(tag + 16);
            const u32 width = read_u32(tag + 20);
            const u32 height = read_u32(tag + 24);
            const u8 bpp = tag[28];
            const u8 fb_type = tag[29];

            if (address <= 0xFFFFFFFFull && width >= 640u && width <= 1920u &&
                height >= 400u && height <= 1200u && bpp == 32u &&
                fb_type == 1u && pitch >= width * 4u) {
                fb_width = width;
                fb_height = height;
                fb_pitch = pitch;
                fb_bpp = bpp;
                red_pos = tag[32];
                red_size = tag[33];
                green_pos = tag[34];
                green_size = tag[35];
                blue_pos = tag[36];
                blue_size = tag[37];
                framebuffer = reinterpret_cast<volatile u8*>(static_cast<u32>(address));
                if (red_size == 0 || green_size == 0 || blue_size == 0 ||
                    red_pos + red_size > 32 || green_pos + green_size > 32 ||
                    blue_pos + blue_size > 32) return false;
                ready = true;
                gfx_clear(0x101827u);
                return true;
            }
        }
        if (type == 0u) break;
        offset = (offset + size + 7u) & ~7u;
    }
    return false;
}

extern "C" bool graphics_ready() { return ready; }
extern "C" u32 graphics_width() { return fb_width; }
extern "C" u32 graphics_height() { return fb_height; }

extern "C" void gfx_pixel(int x, int y, u32 color) {
    if (!ready || x < 0 || y < 0 ||
        static_cast<u32>(x) >= fb_width || static_cast<u32>(y) >= fb_height) return;
    pixel_unchecked(x, y, color);
}

extern "C" u32 gfx_get_pixel(int x, int y) {
    if (!ready || x < 0 || y < 0 ||
        static_cast<u32>(x) >= fb_width || static_cast<u32>(y) >= fb_height) return 0;
    const volatile u8* p = framebuffer + static_cast<u32>(y) * fb_pitch +
                           static_cast<u32>(x) * (fb_bpp / 8u);
    const u32 packed = static_cast<u32>(p[0]) |
                       (static_cast<u32>(p[1]) << 8) |
                       (static_cast<u32>(p[2]) << 16) |
                       (fb_bpp == 32 ? (static_cast<u32>(p[3]) << 24) : 0u);
    const u8 r = unpack_channel(packed, red_size, red_pos);
    const u8 green = unpack_channel(packed, green_size, green_pos);
    const u8 b = unpack_channel(packed, blue_size, blue_pos);
    return (static_cast<u32>(r) << 16) |
           (static_cast<u32>(green) << 8) | static_cast<u32>(b);
}

extern "C" void gfx_clear(u32 color) {
    if (!ready) return;
    const u32 packed = pack_rgb(color);
    for (u32 y = 0; y < fb_height; ++y) {
        for (u32 x = 0; x < fb_width; ++x)
            pixel_packed_unchecked(static_cast<int>(x), static_cast<int>(y), packed);
    }
}

extern "C" void gfx_rect(int x, int y, int width, int height, u32 color) {
    if (!ready || width <= 0 || height <= 0) return;
    int x0 = x < 0 ? 0 : x;
    int y0 = y < 0 ? 0 : y;
    int x1 = x + width;
    int y1 = y + height;
    if (x1 > static_cast<int>(fb_width)) x1 = static_cast<int>(fb_width);
    if (y1 > static_cast<int>(fb_height)) y1 = static_cast<int>(fb_height);
    if (x0 >= x1 || y0 >= y1) return;
    const u32 packed = pack_rgb(color);
    for (int py = y0; py < y1; ++py)
        for (int px = x0; px < x1; ++px)
            pixel_packed_unchecked(px, py, packed);
}

extern "C" void gfx_text(int x, int y, const char* text, u32 color, u32 scale) {
    if (!ready || text == nullptr) return;
    if (scale == 0) scale = 1;
    int cursor = x;
    while (*text != '\0') {
        const u8* rows = glyph(*text++);
        for (int row = 0; row < 7; ++row) {
            for (int col = 0; col < 5; ++col) {
                if ((rows[row] & (1u << (4 - col))) != 0)
                    gfx_rect(cursor + col * static_cast<int>(scale),
                             y + row * static_cast<int>(scale),
                             static_cast<int>(scale), static_cast<int>(scale), color);
            }
        }
        cursor += static_cast<int>(6u * scale);
    }
}
