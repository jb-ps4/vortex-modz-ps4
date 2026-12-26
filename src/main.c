#include <stdio.h>
#include "plugin.h"
#include "menu.h"

int vortex_init(void)
{
    printf("VORTEX MODZ v0.1 starting...\n");
    vortex_show_menu();
    return 0;
}

void vortex_shutdown(void)
{
    printf("VORTEX MODZ shutting down...\n");
}

int main(void)
{
    return vortex_init();
}
