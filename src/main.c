#include <libdragon.h>
#include <stdint.h>

#define SCREEN_W 320
#define SCREEN_H 240
#define GROUND_Y 200
#define FP 256   /* punto fijo: 256 = 1.0 */

int main(void)
{
    console_init();
    console_set_render_mode(RENDER_MANUAL);
    controller_init();

    int x = 160 * FP, y = GROUND_Y * FP;
    int vx = 0, vy = 0;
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

        int accel = on_ground ? 90 : 50;
        if (stick > 10)       vx += accel;
        else if (stick < -10) vx -= accel;
        else                  vx = on_ground ? (vx * 230) / 256 : (vx * 253) / 256;

        if (vx > 6 * FP)  vx = 6 * FP;
        if (vx < -6 * FP) vx = -6 * FP;

        if (down.c[0].A && on_ground) { vy = -1920; on_ground = 0; }

        vy += 115;
        x += vx;
        y += vy;

        if (y >= GROUND_Y * FP) { y = GROUND_Y * FP; vy = 0; on_ground = 1; }
        if (x < 8 * FP) { x = 8 * FP; vx = 0; }
        if (x > (SCREEN_W - 8) * FP) { x = (SCREEN_W - 8) * FP; vx = 0; }

        display_context_t disp;
        while (!(disp = display_lock()));
        graphics_fill_screen(disp, sky);
        graphics_draw_box(disp, 0, GROUND_Y + 8, SCREEN_W, SCREEN_H - GROUND_Y - 8, grass);
        graphics_draw_box(disp, x / FP - 8, y / FP - 16, 16, 24, blue);
        graphics_set_color(white, black);
        graphics_draw_text(disp, 20, 20, "SONIC64 - prueba 1");
        graphics_draw_text(disp, 20, 32, "Stick: mover   A: saltar");
        display_show(disp);
    }
}
