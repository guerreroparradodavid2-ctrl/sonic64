// SONIC64 - prototipo puerta 2 (API clasica de libdragon)
#include <libdragon.h>
#include <stdint.h>

#define SCREEN_W 320
#define SCREEN_H 240
#define GROUND_Y 200

int main(void)
{
    display_init(RESOLUTION_320x240, DEPTH_16_BPP, 2, GAMMA_NONE, ANTIALIAS_RESAMPLE);
    controller_init();

    float x = 160.0f, y = GROUND_Y;
    float vx = 0.0f, vy = 0.0f;
    int on_ground = 1;

    uint32_t blue  = graphics_make_color(30, 90, 230, 255);
    uint32_t sky   = graphics_make_color(90, 170, 255, 255);
    uint32_t grass = graphics_make_color(40, 160, 60, 255);
    uint32_t white = graphics_make_color(255, 255, 255, 255);
    uint32_t black = graphics_make_color(0, 0, 0, 255);

    while (1) {
        controller_scan();
        struct controller_data down = get_keys_down();
        struct controller_data held = get_keys_held();
        int stick = held.c[0].x;

        float accel = on_ground ? 0.35f : 0.20f;
        if (stick > 10)       vx += accel;
        else if (stick < -10) vx -= accel;
        else                  vx *= on_ground ? 0.90f : 0.99f;

        if (vx > 6.0f) vx = 6.0f;
        if (vx < -6.0f) vx = -6.0f;

        if (down.c[0].A && on_ground) { vy = -7.5f; on_ground = 0; }

        vy += 0.45f;
        x += vx;
        y += vy;

        if (y >= GROUND_Y) { y = GROUND_Y; vy = 0; on_ground = 1; }
        if (x < 8) { x = 8; vx = 0; }
        if (x > SCREEN_W - 8) { x = SCREEN_W - 8; vx = 0; }

        display_context_t disp;
        while (!(disp = display_lock()));
        graphics_fill_screen(disp, sky);
        graphics_draw_box(disp, 0, GROUND_Y + 8, SCREEN_W, SCREEN_H - GROUND_Y - 8, grass);
        graphics_draw_box(disp, (int)x - 8, (int)y - 16, 16, 24, blue);
        graphics_set_color(white, black);
        graphics_draw_text(disp, 20, 20, "SONIC64 - prueba 1");
        graphics_draw_text(disp, 20, 32, "Stick: mover   A: saltar");
        display_show(disp);
    }
}
