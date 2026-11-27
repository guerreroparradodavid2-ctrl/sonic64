#include <libdragon.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    console_init();
    console_set_render_mode(RENDER_MANUAL);

    uint32_t red   = graphics_make_color(255, 0, 0, 255);
    uint32_t green = graphics_make_color(0, 200, 0, 255);
    uint32_t blue  = graphics_make_color(0, 0, 255, 255);
    uint32_t white = graphics_make_color(255, 255, 255, 255);
    uint32_t black = graphics_make_color(0, 0, 0, 255);

    int frame = 0;
    float fx = 20.0f;

    while (1) {
        int fase = (frame / 90) % 5;
        display_context_t disp;
        while (!(disp = display_lock()));

        if (fase == 0) {
            graphics_fill_screen(disp, black);
            graphics_set_color(white, black);
            graphics_draw_text(disp, 20, 20, "FASE 0: solo texto");
        } else if (fase == 1) {
            graphics_fill_screen(disp, red);
            graphics_set_color(white, red);
            graphics_draw_text(disp, 20, 20, "FASE 1: pantalla roja");
        } else if (fase == 2) {
            graphics_fill_screen(disp, green);
            graphics_draw_box(disp, 100, 100, 80, 40, blue);
            graphics_set_color(white, green);
            graphics_draw_text(disp, 20, 20, "FASE 2: verde + caja azul");
        } else if (fase == 3) {
            int xi = 20 + (frame % 200);
            graphics_fill_screen(disp, black);
            graphics_draw_box(disp, xi, 100, 30, 30, red);
            graphics_set_color(white, black);
            graphics_draw_text(disp, 20, 20, "FASE 3: caja que se mueve (enteros)");
        } else {
            fx += 1.5f;
            if (fx > 280.0f) fx = 20.0f;
            graphics_fill_screen(disp, black);
            graphics_draw_box(disp, (int)fx, 100, 30, 30, green);
            graphics_set_color(white, black);
            graphics_draw_text(disp, 20, 20, "FASE 4: caja que se mueve (float)");
        }
        display_show(disp);
        frame++;
    }
}
