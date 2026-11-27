#include <libdragon.h>
#include <stdio.h>

int main(void)
{
    console_init();
    console_set_render_mode(RENDER_MANUAL);
    controller_init();
    int n = 0;
    while (1) {
        controller_scan();
        struct controller_data held = get_keys_held();
        console_clear();
        printf("SONIC64 - prueba de mando\n");
        printf("Frame: %d\n", n++);
        printf("Stick X: %d  Y: %d\n", held.c[0].x, held.c[0].y);
        printf("A: %d  B: %d  Start: %d\n", held.c[0].A, held.c[0].B, held.c[0].start);
        console_render();
    }
}
