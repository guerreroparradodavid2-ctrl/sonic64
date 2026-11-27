// SONIC64 - prototipo puerta 2: arranca en N64 (4 MB, sin Expansion Pak)
// Mueve un "Sonic" (cuadrado azul) con aceleracion, friccion y salto.
#include <libdragon.h>
#include <stdint.h>

#define SCREEN_W 320
#define SCREEN_H 240
#define GROUND_Y 200

int main(void)
{
    display_init(RESOLUTION_320x240, DEPTH_16_BPP, 2, GAMMA_NONE, FILTERS_RESAMPLE);
    joypad_init();

    float x = 160.0f, y = GROUND_Y;
    float vx = 0.0f, vy = 0.0f;
    int on_ground = 1;

    uint32_t blue  = graphics_make_color(30, 90, 230, 255);
    uint32_t sky   = graphics_make_color(90, 170, 255, 255);
    uint32_t grass = graphics_make_color(40, 160, 60, 255);
    uint32_t white = graphics_make_color(255, 255, 255, 255);

    while (1) {
        joypad_poll();
        joypad_inputs_t in = joypad_get_inputs(JOYPAD_PORT_1);
        joypad_buttons_t pressed = joypad_get_buttons_pressed(JOYPAD_PORT_1);

        float accel = on_ground ? 0.35f : 0.20f;
        if (in.stick_x > 10)       vx += accel;
        else if (in.stick_x < -10) vx -= accel;
        else                       vx *= on_ground ? 0.90f : 0.99f;

        if (vx > 6.0f) vx = 6.0f;
        if (vx < -6.0f) vx = -6.0f;

        if (pressed.a && on_ground) { vy = -7.5f; on_ground = 0; }

        vy += 0.45f;
        x += vx;
        y += vy;

        if (y >= GROUND_Y) { y = GROUND_Y; vy = 0; on_ground = 1; }
        if (x < 8) { x = 8; vx = 0; }
        if (x > SCREEN_W - 8) { x = SCREEN_W - 8; vx = 0; }

        surface_t *d = display_get();
        graphics_fill_screen(d, sky);
        graphics_draw_box(d, 0, GROUND_Y + 8, SCREEN_W, SCREEN_H - GROUND_Y - 8, grass);
        graphics_draw_box(d, (int)x - 8, (int)y - 16, 16, 24, blue);
        graphics_set_color(white, 0);
        graphics_draw_text(d, 20, 20, "SONIC64 - prueba 1");
        graphics_draw_text(d, 20, 32, "Stick: mover   A: saltar");
        display_show(d);
    }
}
