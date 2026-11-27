#include <libdragon.h>
#include <stdio.h>

int main(void)
{
    console_init();
    console_set_render_mode(RENDER_MANUAL);
    int n = 0;
    while (1) {
        console_clear();
        printf("SONIC64 - prueba de texto\n");
        printf("Si ves esto, la ROM arranca.\n");
        printf("Contador: %d\n", n++);
        console_render();
    }
}
