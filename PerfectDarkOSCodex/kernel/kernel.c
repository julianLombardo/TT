#include <stdint.h>

#define VGA_WIDTH 320
#define VGA_HEIGHT 200
#define VGA_MEM ((uint8_t*)0xA0000)

static inline void putpixel(int x, int y, uint8_t color) {
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT) return;
    VGA_MEM[y * VGA_WIDTH + x] = color;
}

static void fill_rect(int x, int y, int w, int h, uint8_t color) {
    for (int yy = 0; yy < h; yy++) {
        for (int xx = 0; xx < w; xx++) {
            putpixel(x + xx, y + yy, color);
        }
    }
}

static void clear_screen(uint8_t color) {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        VGA_MEM[i] = color;
    }
}

static uint32_t rng_state = 0xC0FFEEu;
static uint32_t rng_next(void) {
    rng_state = rng_state * 1664525u + 1013904223u;
    return rng_state;
}

static void draw_galaxy_bg(void) {
    // Simple vertical gradient + starfield
    for (int y = 0; y < VGA_HEIGHT; y++) {
        uint8_t base = (uint8_t)(2 + (y * 6) / VGA_HEIGHT); // dark blues
        for (int x = 0; x < VGA_WIDTH; x++) {
            VGA_MEM[y * VGA_WIDTH + x] = base;
        }
    }

    for (int i = 0; i < 180; i++) {
        int x = (int)(rng_next() % VGA_WIDTH);
        int y = (int)(rng_next() % VGA_HEIGHT);
        uint8_t c = (uint8_t)(12 + (rng_next() % 4));
        putpixel(x, y, c);
    }
}

static void draw_aqua_ui(void) {
    // Top menu bar
    fill_rect(0, 0, VGA_WIDTH, 16, 9);

    // Window body
    int wx = 40, wy = 32, ww = 240, wh = 140;
    fill_rect(wx, wy, ww, wh, 7);
    fill_rect(wx, wy, ww, 12, 8); // title bar

    // Aqua-style buttons (red, yellow, green)
    fill_rect(wx + 6, wy + 3, 6, 6, 4);
    fill_rect(wx + 16, wy + 3, 6, 6, 14);
    fill_rect(wx + 26, wy + 3, 6, 6, 10);

    // Dock placeholder
    fill_rect(40, 180, 240, 14, 8);

    // Icon placeholders
    for (int i = 0; i < 5; i++) {
        fill_rect(60 + i * 40, 182, 10, 10, 11);
    }
}

void kmain(void) {
    clear_screen(0);
    draw_galaxy_bg();
    draw_aqua_ui();

    // Idle loop
    while (1) {
        __asm__ __volatile__("hlt");
    }
}
